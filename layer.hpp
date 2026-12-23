#pragma once

#include "Matrix.hpp"
#include "randomgen.hpp"
#include "activations.hpp"




//describes ONE layer: what the user (and later the genome) chooses
//the input size is NOT here: the network works it out and passes it to Layer as `prev`
//example: {4, ACTIVATION::RELU} = 4 neurons using ReLU
struct layer_descp{
    int neurons;



    ACTIVATION a_;

};

//one fully connected layer:  a = f(W*x + b)
//shapes (n = this layer's neurons, p = prev = number of inputs coming in):
//  x (input)  : p x 1        W (weights) : n x p
//  b (bias)   : n x 1        a (output)  : n x 1
template <typename T>
class Layer{
    private:

        Matrix<T> weights;   //n x p, one row per neuron, one weight per input
        Matrix<T> bias;      //n x 1

        RandomGen gen;       //seeded from the clock: weights differ every run (not reproducible yet)
        Matrix<T> lastinput;  //x from the last forward(), needed by backward() for dW
        Matrix<T> lastoutput; //a from the last forward(), needed by backward() for f'
        Matrix<T> dW;        //weight gradient from the last backward(), same shape as weights
        Matrix<T> db;        //bias gradient from the last backward(), same shape as bias
        ACTIVATION a;
    public:

        //l = what the layer is, prev = how many inputs come in
        //(network input size for the first layer, previous layer's neurons otherwise)
        //Matrix has no default constructor, so every Matrix member MUST be in this initializer list
        Layer(const layer_descp& l,int prev) :
            weights(l.neurons,prev),
            bias(l.neurons,1),gen(),lastinput(prev,1),lastoutput(l.neurons,1),dW(l.neurons,prev),db(l.neurons,1){

            //keep the range small: big weights (e.g. -10..10) saturate the sigmoid,
            //its derivative becomes ~0 and learning stops
            weights.randomize(gen,-1,1);
            bias.randomize(gen,-1,1);
            a = l.a_;
            
        }


       

        ACTIVATION get_activation()const{
            return a;
        }
        //forward pass: a = f(W*x + b)
        //stores x and a because backward() needs them
        //(that's why this isn't const: it changes lastinput/lastoutput)
        Matrix<T> forward(const Matrix<T>& activation) {
            lastinput =activation;
            Matrix<T> m =  weights * activation + bias;


            switch(a){
                case ACTIVATION::RELU: Relu(m); break;
                case ACTIVATION::SIGMOID: sgmid(m); break;
            }
            lastoutput = m;
            return m;
        }

        //backward pass. `loss` is NOT the loss: it's dL/da, "how much the loss changes
        //when this layer's output changes" (n x 1). it comes from grad_loss for the last
        //layer, and from the next layer's returned dx for every other layer.
        //
        //  f'    = activation derivative from the stored output
        //  delta = dL/da ⊙ f'          (n x 1)  blame on each neuron
        //  dW    = delta * x^T         (n x p)  how each weight should change
        //  db    = delta               (n x 1)
        //  dx    = W^T * delta         (p x 1)  blame passed back to the previous layer
        //
        //only computes and stores dW/db; update() applies them.
        //dx uses the OLD weights, so call update() only AFTER this.
        //(one-neuron intuition: out = w*x, error = out - target, dW = error * x)
        Matrix<T> backward(const Matrix<T>& loss){
            Matrix<T> fd = lastoutput; //copy just to give fd the right shape; overwritten below
            switch(a){
                case ACTIVATION::RELU: fd = dRELU_fromoutput(lastoutput); break;
                case ACTIVATION::SIGMOID: fd = dsgmid_fromoutput(lastoutput); break;
            }

            Matrix<T> delta = loss.hadamard(fd);

            dW = delta * lastinput.Transpose();

            db = delta;

            Matrix<T> dx = weights.Transpose() * db;


            return dx;




        }

        //gradient descent step: move against the gradient (minus = make the loss go DOWN)
        //lr = learning rate = step size (e.g. 0.1). too big overshoots, too small is slow
        void update(T lr){
            weights =  weights - dW*lr;
            bias = bias - db*lr;
        }

};