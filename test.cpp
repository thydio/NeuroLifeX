#include "Matrix.hpp"
#include "activations.hpp"
#include "utils.hpp"
#include "randomgen.hpp"
#include <iostream>
#include "network.hpp"
using namespace std;


int main(void){

   vector<layer_descp> l= {
    {2,ACTIVATION::SIGMOID},
    {3,ACTIVATION::RELU},
    {1,ACTIVATION::SIGMOID},
   };

   NeuralNetwork<double> n(2,l,0.01);
   
   
   
}