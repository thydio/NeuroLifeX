#pragma once
#include <iostream>
#include "Matrix.hpp"
#include "network.hpp"

//prints a matrix and its shape
template <typename T>
void print_m(const Matrix<T>& m){
    int rows = m.rows();
    int columns = m.columns();


    for(int i = 0;i < rows;i++){
        std::cout << "|\t" ;
        for(int j=0; j < columns;j++){
            std::cout << m(i,j) << "\t";
        }
        std::cout << "|" << std::endl;
    }

    std::cout << "(" << rows << " x " << columns << ")" << std::endl;
}


//ONE training step on ONE example: forward -> gradient -> backward + update.
//network is passed by reference (&) so the real network is trained, not a copy.
//for a dataset (e.g. XOR's 4 examples), call this for every example, once per epoch.
//TODO (work in progress):
//  - return the loss instead of printing it (printing every step floods the screen),
//    then sum the losses per epoch in main and print every few hundred epochs
//  - if the shapes don't match it silently does nothing; print or throw instead
template <typename T>
void train(Matrix<T> inputs,NeuralNetwork<T>& network,Matrix<T> Expectedoutput ){
    Matrix<T> output = network.forward(inputs);
    T loss = 0;
    if (Expectedoutput.size() == output.size()){
        
            
            Matrix<T> gloss = output.grad_loss(Expectedoutput);
            network.backward(gloss);
            loss  = gloss.loss();

            std::cout << "LOSS:" << loss << std::endl;
            
        
    }

}