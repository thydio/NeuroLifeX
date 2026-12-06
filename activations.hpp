#pragma once
#include "Matrix.hpp"
#include  <cmath>



enum class ACTIVATION{

    
    RELU,
    SIGMOID
};
template <typename T>

void Relu(Matrix<T>& m){
    int row = m.rows();
    int columns = m.columns();

    
    for(int i = 0; i < row;i++){
        for(int j = 0; j < columns; j++){
            if (m(i,j) < 0){
                m(i,j) =T(0);
            }
        }
    }
}
template <typename T>
void sgmid(Matrix<T>& m){
    int row = m.rows();
    int columns = m.columns();
    for(int i = 0; i < row;i++){
        for(int j = 0; j < columns; j++){
          
            m(i,j) =1/(1+std::exp(-m(i,j)));
          
        }
    }
}

template <typename T>
Matrix<T> dsgmid_fromoutput(const Matrix<T>& m){
    Matrix<T> j(m.rows(),m.columns());

    j = m.hadamard((m-1) * -1);

    return j;
}