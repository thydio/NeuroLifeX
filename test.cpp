#include "Matrix.hpp"
#include "activations.hpp"
#include "utils.hpp"
#include "randomgen.hpp"
#include <iostream>
#include "network.hpp"
using namespace std;


//build:  g++ -std=c++17 -Wall -Wextra -O2 test.cpp -o test
//
//WORK IN PROGRESS: XOR test (proves the network learns a pattern, not just one answer)
//TODO:
//  1. 4 inputs (2x1) and 4 targets (1x1) in two vector<Matrix<double>>:
//       [0,0]->0   [0,1]->1   [1,0]->1   [1,1]->0
//  2. epoch loop (~5000), inside it loop over the 4 examples calling train(...)
//  3. print the summed loss every 500 epochs, it should go down
//  4. after training, print n.forward(input) for all 4 (want ~0, ~1, ~1, ~0)
//  if it gets stuck at ~0.5: raise lr (0.01 is slow, try 0.1-0.5), try {4 RELU},{1 SIGMOID}, or rerun
int main(void){

   vector<layer_descp> l= {
    {2,ACTIVATION::SIGMOID},
    {3,ACTIVATION::RELU},
    {1,ACTIVATION::SIGMOID},
   };

   NeuralNetwork<double> n(2,l,0.01);
   
   
   
}