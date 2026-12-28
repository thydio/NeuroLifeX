# make        -> build ./sim
# make run    -> build and run
# make clean  -> delete everything that was built

CXX      = g++
# -MMD -MP writes down which headers each .cpp uses, so editing a header
# rebuilds only the files that include it
CXXFLAGS = -std=c++17 -Wall -Wextra -g -MMD -MP -ISimulation -isystem external/raylib/include
# rpath tells ./sim where to find libraylib.so when it runs
LDFLAGS  = -Lexternal/raylib/lib -lraylib -Wl,-rpath,'$$ORIGIN/external/raylib/lib'

# new .cpp files in Simulation/ are picked up automatically
SRCS = main.cpp $(wildcard Simulation/*.cpp)
OBJS = $(SRCS:%.cpp=build/%.o)

# link: join all the .o files into one program
sim: $(OBJS)
	$(CXX) $(OBJS) -o sim $(LDFLAGS)

# compile: turn each .cpp into its own .o file
build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: sim
	./sim

clean:
	rm -rf build sim

-include $(OBJS:.o=.d)

.PHONY: run clean
