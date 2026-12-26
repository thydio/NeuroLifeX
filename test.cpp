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
    {5,ACTIVATION::RELU},
    {1,ACTIVATION::SIGMOID},
   };

   NeuralNetwork<double> n(2,l,0.1);
   
   Matrix<double> input1(2,1);
   Matrix<double> input2(2,1);
   Matrix<double> input3(2,1);
   Matrix<double> input4(2,1);

   //targets are 1x1 because the last layer has 1 neuron
   Matrix<double> out1(1,1);
   Matrix<double> out2(1,1);
   Matrix<double> out3(1,1);
   Matrix<double> out4(1,1);

   //XOR inputs: (row 0, row 1) of each 2x1 column vector
   input1(0,0) = 0;   input1(1,0) = 0;   //[0,0]
   input2(0,0) = 0;   input2(1,0) = 1;   //[0,1]
   input3(0,0) = 1;   input3(1,0) = 0;   //[1,0]
   input4(0,0) = 1;   input4(1,0) = 1;   //[1,1]

   //XOR targets: 1 when the inputs differ, 0 when they match
   out1(0,0) = 0;
   out2(0,0) = 1;
   out3(0,0) = 1;
   out4(0,0) = 0;

   vector<Matrix<double>> inputs = {input1,input2,input3,input4};
   vector<Matrix<double>> out = {out1,out2,out3,out4};


   int epochs = 5000;

   for(int i = 0; i < epochs;i++){
      for(int j = 0; j < 4;j ++){
         train(inputs[j],n,out[j]);
      }
   }

   //ask the trained network: type two numbers, get its output
   //keeps asking until you type something that isn't a number (e.g. q) or press Ctrl+D
   double a, b;
   while(true){
      cout << "\nEnter two numbers (q to quit): ";
      if(!(cin >> a >> b)){
         break; //cin fails on non-numbers or end of input
      }

      Matrix<double> x(2,1);
      x(0,0) = a;
      x(1,0) = b;

      Matrix<double> y = n.forward(x);
      cout << "XOR(" << a << ", " << b << ") = " << y(0,0)
           << "  -> rounds to " << (y(0,0) >= 0.5 ? 1 : 0) << endl;
   }


}