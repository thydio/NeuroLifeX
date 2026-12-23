#pragma once

#include "layer.hpp"


template <typename T>
class NeuralNetwork{
    private:
        std::vector<Layer<T>> Layers;
        T learningRate;
    public:
        NeuralNetwork(int init_layer_size,const std::vector<layer_descp>& laye,T l){
            int previous_neuron_count_ = init_layer_size;
            learningRate = l;
            for (const layer_descp& a : laye){
                Layers.emplace_back(a,previous_neuron_count_);
                previous_neuron_count_ = a.neurons;

            }

        }
        

        Matrix<T> forward(Matrix<T> input) {
            
            Matrix<T> m = input;
            for( Layer<T>& l : Layers){
                m = l.forward(m);
            }
            return m;
        }

        void backward(Matrix<T> l){
            Matrix<T> loss = l;

            for(auto it = Layers.rbegin(); it != Layers.rend();++it){
                loss = it->backward(loss);

                it->update(learningRate);
            }
        }

        
};