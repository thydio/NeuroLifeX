#pragma once

#include "Matrix.hpp"
#include "randomgen.hpp"
#include "activations.hpp"

template <typename T>
class Layer{
    private:

        Matrix<T> weights;
        Matrix<T> bias;

        RandomGen gen;
        Matrix<T> lastinput;
        Matrix<T> lastoutput;

        ACTIVATION a;
    public:

        Layer(int neurons,int previous_neuron_count,T init_low_bound_weights,T init_high_bound_weights,uint32_t seed,ACTIVATION a_) :
            weights(neurons,previous_neuron_count),
            bias(neurons,1),gen(seed),lastinput(previous_neuron_count,1),lastoutput(neurons,1),{

            weights.randomize(gen,init_low_bound_weights,init_high_bound_weights);
            bias.randomize(gen,init_low_bound_weights,init_high_bound_weights);
            a = a_;
            
        }


       

        ACTIVATION get_activation()const{
            return a;
        }
        Matrix<T> forward(const Matrix<T>& activation){
            lastinput =activation;
            Matrix<T> m =  weights * activation + bias;


            switch(a){
                case ACTIVATION::RELU: Relu(m); break;
                case ACTIVATION::SIGMOID: sgmid(m); break;
            }
            lastoutput = m;
            return m;
        }

};