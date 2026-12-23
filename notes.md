# NeuroLifeX — Design Notes

Artificial-life simulation: creatures with neural-network brains, sensors and
actuators, shaped by evolution and by learning during their lifetime.

---

## ▶ Where I left off (2026-12-23)

**Done:** Matrix library, activations + derivatives, Layer forward/backward/update,
NeuralNetwork forward/backward, loss + gradient, single-step `train()`.
Backprop is verified: a 4 → 4 ReLU → 3 sigmoid network learned a fixed target
exactly (loss 1.13 → ~0). Build order steps 1–3 are done.

**In progress:** XOR test in `test.cpp` (see the TODO comment at the top of `main`).

**Next:**
1. Finish the XOR test (data + epoch loop), check the outputs are ~0, 1, 1, 0.
2. `train()` should return the loss instead of printing it.
3. `grad_loss` should throw on a size mismatch instead of returning zeros.
4. Reproducible randomness: one seeded `RandomGen` per network/world instead of
   the clock seed in every layer.
5. Then step 4 of the build order: a simple world.

**Build:** `g++ -std=c++17 -Wall -Wextra -O2 test.cpp -o test` (no Makefile; raylib
will be added later in `external/`).

**How backprop works, in one line per step** (details in the comments in `layer.hpp`):
forward stores x and a → `grad = output − target` → each layer, last to first:
`δ = grad ⊙ f'(a)`, `dW = δ·xᵀ`, `db = δ`, pass back `Wᵀ·δ` → `W -= lr·dW`.

---

## 1. Overall structure

```
Matrix  ->  Layer  ->  Network  ->  Agent (creature)
                                      ├── Network (brain)
                                      ├── Sensors
                                      ├── Actuators
                                      └── Genome (program)
```

- Agent was first planned to **inherit** from Network.
  **Open decision:** consider **composition** instead (the agent *has a* brain
  rather than *is a* brain). Test: does "the agent is a weighted sum of its
  inputs" make sense?
- Separation of jobs:
  - **Network**: maps inputs to outputs. Knows nothing about evolution.
  - **Genome**: the heritable description.
  - **Agent**: senses the world, feeds the network, acts.

---

## 2. Matrix library (done / in progress)

- Flat `std::vector`, row-major, bounds-checked access.
- `static_assert` restricts `T` to arithmetic types.
- Broadcasting: column vector (rows match, 1 col) and row vector (cols match, 1 row).
- Matrix multiply uses i-j-k loop order (cache friendly).
- Hadamard (element-wise) product, transpose, scalar ops.
- CPU version first; a CUDA backend comes later and is checked against the CPU version.

---

## 3. Activations

- `Relu`, `sgmid`: modify the matrix in place.
- `dsgmid_fromoutput`: takes **σ(x)**, not x, and returns σ(x)(1 − σ(x)).
  Verified against a numerical derivative (max error ~7e-12).
- **Rule to decide:** do all activation derivatives take the activation
  *output*? Pick one convention and name things to match.
- Open: what should activations do for `Matrix<int>`?
- Open: in-place activations destroy the input. Is that okay once the backward
  pass needs stored values?

---

## 4. Layer (in progress)

- Weights shape: `(neurons, previous_neuron_count)`.
- Matrix has no default constructor, so initialize the weights in the
  constructor's member initializer list.
- Open: should layer size be changeable after construction? (Setters can leave
  the weights out of sync with the layer's size.)
- Open: inputs as a column vector, or rows of samples? Must match the direction
  of the bias broadcast.
- A layer also needs to store: bias `b`, and the activation `a` from the forward
  pass for use in the backward pass.
- Forward: `a = σ(W·x + b)`
- Backward: `δ = (upstream gradient) ⊙ σ'(a)`, `dW = δ·xᵀ`, passed back: `Wᵀ·δ`

---

## 5. Genome

### 5.1 What it encodes
- Number of layers, neurons per layer.
- Sensors (perception) and actuators, with their parameters.
- **Not** weights: weights are not inherited genetically.
- Input layer size = number of sensor values; output size = number of actuator
  values. **Derive these from the sensor/actuator genes**; don't store them
  separately, or a mutation could make them disagree.

### 5.2 The genome is a program
- Each creature has its own genome program written in a small genome language
  (developmental / indirect encoding).
- Proposed: the program runs **once at birth** and builds the brain and body;
  the neural network handles behavior during life. (Confirm.)
- Keep everything that reads the genome in one builder/interpreter
  (genome -> creature) so the rest of the simulation doesn't depend on it.

### 5.3 Language design rules
- **Every possible program must be valid**: no syntax errors, no crash states.
- Store genomes as a **list of instructions** (opcode + numeric arguments), not text.
- Nonsense values (negative neuron counts, unknown opcodes): **clamp or wrap**,
  don't reject.
- **Always stops:** a step budget limits how many instructions run.
- Repeated structure: prefer a "repeat the next K instructions R times"
  instruction over free-form jumps.

### 5.4 Mutation and crossover
- Mutations: change an argument, swap an opcode, insert, delete, **duplicate a
  block** (gene duplication is a major source of new features).
- Mostly small steps (e.g. range 5 -> 6), with occasional big jumps (switching
  to a different channel). Decide how often each happens.
- Crossover: cut two parents' programs and join the halves. Check that the
  result is still meaningful.

### 5.5 Exercise (to do, on paper)
1. Design 5–8 opcodes.
2. Hand-write a genome: 2 eyes, 1 hidden layer of 6 neurons, 2 muscles.
3. Apply 3 random mutations by hand. Does every result give a sensible creature?
4. List 4–5 world channels and write sensor genes that combine them.
5. For the sensor gene, decide what each field means and what range it can take.

---

## 6. Sensors and actuators

- **The world provides primitives** (fixed physics):
  - Channels to read: light, chemical A/B, temperature, nearby movement, other
    creatures' signals, …
  - Effects: push, emit chemical, eat, attach, …
- **The genome builds sensors and actuators from these primitives.** A sensor gene picks:
  - which channel(s)
  - direction and range
  - transform: raw value / change over time / difference between two points (gradient)
  - how many values it sends into the brain
- New sensors = new combinations of primitives (e.g. smell direction, motion
  detection, receiving signals, which would let communication evolve).
- **Decision:** new sensors arise through **evolution**, not during a
  creature's life. Brains never resize while running.
- Novelty is limited by how rich the world is: design the world with as much
  care as the creatures.

### Rules for evolved sensors
- **Start new sensor connections near zero** so a new sensor doesn't disrupt a
  working brain.
- **Sensors cost energy**, so useless ones get removed by selection.
- Small parameter mutations should be common; channel swaps should be rare.

---

## 7. Learning

### 7.1 Three kinds of adaptation
1. **Evolution**: shapes the structure (brain size, sensors, actuators).
2. **Learning from experience** during life: energy gained/lost, pain, survival.
3. **Teaching from parents** during life (not genetic inheritance).

### 7.2 Teaching from parents (implement first)
- Imitation gives backprop a target: the child is compared to the parent's
  output for the same situation, so it's standard supervised learning.
- Open: what does the child observe — only the parent's actions?
- Open: parent and child may have different networks or sensors. Compare on
  **actions**, not internal weights.
- Bad parents teach bad habits: a bug, or an interesting feature?

### 7.3 Learning from reward (later)
- Reward says good/bad, never the correct output: this is reinforcement learning.
- Credit assignment problem: which earlier action caused a later reward?
- Keywords: **REINFORCE / policy gradient** (uses backprop), **reward-modulated
  Hebbian learning** (no backprop, brain-like).

---

## 8. Build order

1. ✅ Fix `layer.hpp`.
2. ✅ `Network` with a forward pass only; check that numbers flow through.
3. ✅ Backward pass + loss (verified on a fixed target; XOR test in progress).
4. Simple fixed world with a few channels and effects.
5. Genome program + builder (genome -> creature).
6. Evolution: mutation, selection, reproduction.
7. Teaching from parents during life.
8. Reward-based learning.
9. Open-ended sensors and actuators from world primitives.
10. CUDA backend (many small networks, so think about batching).
