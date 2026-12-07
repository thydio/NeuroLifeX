#pragma once

#include "Matrix.hpp"
#include "randomgen.hpp"
#include "activations.hpp"



template <typename T>
struct layer_descp{
    int neurons;
    int previous_neuron_count;
    T init_low_bound_weights;
    T init_high_bound_weights;
    uint32_t seed;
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

        ACTIVATION a;
    public:

        Layer(const layer_descp<T>& l) :
            weights(l.neurons,l.previous_neuron_count),
            bias(l.neurons,1),gen(l.seed),lastinput(l.previous_neuron_count,1),lastoutput(l.neurons,1){

            weights.randomize(gen,l.init_low_bound_weights,l.init_high_bound_weights);
            bias.randomize(gen,l.init_low_bound_weights,l.init_high_bound_weights);
            a = l.a_;
            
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