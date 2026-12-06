#pragma once
#include <iostream>
#include "Matrix.hpp"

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

