#pragma once
#include "Matrix.hpp"
#include  <cmath>



//which activation a layer uses; Layer::forward and Layer::backward switch on this
//to add a new one: add it here, write the function + its derivative below,
//and add a case to BOTH switches in layer.hpp
enum class ACTIVATION{


    RELU,
    SIGMOID
};

//NOTE: Relu and sgmid change the matrix IN PLACE (they don't return a new one)

//ReLU: f(x) = max(0, x). negatives become 0, positives stay the same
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
//sigmoid: f(x) = 1 / (1 + e^-x). squashes any number into (0, 1)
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

//DERIVATIVES
//convention: every derivative takes the activation's OUTPUT a = f(x), not the input x,
//because the layer stores its output (lastoutput) during forward

//sigmoid derivative from output: f'(x) = a * (1 - a)
//(m - 1) * -1 is (1 - a). checked against a numerical derivative (error ~7e-12)
template <typename T>
Matrix<T> dsgmid_fromoutput(const Matrix<T>& m) {
    Matrix<T> j(m.rows(),m.columns());

    j = m.hadamard((m-1) * -1);

    return j;
}

//ReLU derivative from output: 1 where a > 0 (neuron was "on"), else 0
//works from the output because ReLU's output is > 0 exactly when its input was > 0
//(an output of 0 means the input was <= 0, so the derivative is 0)
template <typename T>

Matrix<T> dRELU_fromoutput(const Matrix<T>& m) {
    Matrix<T> k(m.rows(),m.columns());
    for(int i = 0; i < m.rows();i++){
        for(int j = 0; j < m.columns(); j++){
            if (m(i,j) > 0){
                k(i,j) =T(1);
            }else{
                k(i,j) = T(0);
            }
           
        }
    }
    return k;
}