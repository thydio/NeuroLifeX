#pragma once
#include <iostream>
#include "Matrix.hpp"
#include "network.hpp"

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