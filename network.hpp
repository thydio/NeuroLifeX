#pragma once

#include "layer.hpp"


template <typename T>
class NeuralNetwork{
    private:
        std::vector<Layer<T>> Layers;
        std::vector<int> sizes;
    public:
        NeuralNetwork(){
            
        }
};