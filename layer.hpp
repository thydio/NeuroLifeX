#pragma once

#include "Matrix.hpp"
#include "randomgen.hpp"
#include "activations.hpp"




struct layer_descp{
    int neurons;
   
    

    ACTIVATION a_;

};
template <typename T>
class Layer{
    private:

        Matrix<T> weights;
        Matrix<T> bias;

        RandomGen gen;
        Matrix<T> lastinput;
        Matrix<T> lastoutput;
        Matrix<T> dW;
        Matrix<T> db;
        ACTIVATION a;
    public:

        Layer(const layer_descp& l,int prev) :
            weights(l.neurons,prev),
            bias(l.neurons,1),gen(),lastinput(prev,1),lastoutput(l.neurons,1),dW(l.neurons,prev),db(l.neurons,1){

            weights.randomize(gen,-1,1);
            bias.randomize(gen,-1,1);
            a = l.a_;
            
        }


       

        ACTIVATION get_activation()const{
            return a;
        }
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

        Matrix<T> backward(const Matrix<T>& loss){
            Matrix<T> fd = lastoutput;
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

        void update(T lr){
            weights =  weights - dW*lr;
            bias = bias - db*lr;
        }

};