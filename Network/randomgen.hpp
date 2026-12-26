#pragma once
#include <chrono>
#include <cstdint>

class RandomGen{
    private:
        uint32_t state;
    public:
        RandomGen(uint32_t seed){
            if(seed == 0){
                seed  = 1;
            }
            state = seed;
        }
       RandomGen() : RandomGen(static_cast<uint32_t>(std::chrono::high_resolution_clock::now().time_since_epoch().count())) {}
        uint32_t gen(){
            state ^= state << 13;
            state ^= state >> 17;
            state ^= state << 5;

            return state;
        }


        template <typename T>
        T uniform(T low,T high){
            T r = gen()/ 4294967296.0;
            T range = high - low;

            return low + range*r;
        }

        int uniformi(int low ,int high){
            uint32_t count = high-low+1;
            return low + gen() % count;
        }
      
};