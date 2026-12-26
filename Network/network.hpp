#pragma once

#include "layer.hpp"


//a stack of layers. Knows nothing about evolution or creatures, it only maps inputs to outputs
//and learns with backprop.
//
//example: 2 inputs -> 4 ReLU -> 1 sigmoid, learning rate 0.5
//    std::vector<layer_descp> l = { {4, ACTIVATION::RELU}, {1, ACTIVATION::SIGMOID} };
//    NeuralNetwork<double> n(2, l, 0.5);
template <typename T>
class NeuralNetwork{
    private:
        std::vector<Layer<T>> Layers;
        T learningRate;
    public:
        //init_layer_size = number of input values (e.g. sensor count)
        //laye            = one description per layer, first to last
        //l               = learning rate
        //each layer gets `prev` = the size of whatever comes before it
        NeuralNetwork(int init_layer_size,const std::vector<layer_descp>& laye,T l){
            int previous_neuron_count_ = init_layer_size;
            learningRate = l;
            for (const layer_descp& a : laye){
                Layers.emplace_back(a,previous_neuron_count_);
                previous_neuron_count_ = a.neurons;

            }

        }
        

        //runs the input through every layer, first to last. input: (inputs x 1)
        Matrix<T> forward(Matrix<T> input) {
            
            Matrix<T> m = input;
            for( Layer<T>& l : Layers){
                m = l.forward(m);
            }
            return m;
        }

        //backprop through all layers, LAST to first, and update each one.
        //l = dL/da for the output layer, i.e. output.grad_loss(target)
        //each layer's returned dx becomes the dL/da of the layer before it.
        //updating right after each layer's backward is safe: dx was already computed with
        //the old weights, and earlier layers never use this layer's weights.
        //this updates after EVERY example (stochastic gradient descent); batching comes later.
        void backward(Matrix<T> l){
            Matrix<T> loss = l;

            for(auto it = Layers.rbegin(); it != Layers.rend();++it){
                loss = it->backward(loss);

                it->update(learningRate);
            }
        }

        
};