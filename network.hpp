#pragma once

#include "layer.hpp"


template <typename T>
class NeuralNetwork{
    private:
        std::vector<Layer<T>> Layers;
       
    public:
        NeuralNetwork(int init_layer_size,const std::vector<layer_descp<T>>& laye){
            int previous_neuron_count_ = init_layer_size;

            for (const layer_descp<T>& a : laye){
                layer_descp<T> copy = a;
                copy.previous_neuron_count = previous_neuron_count_;
                Layers.emplace_back(copy);
                previous_neuron_count_ = copy.neurons;

            }

        }
};