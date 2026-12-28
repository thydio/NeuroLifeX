#pragma once

#include "World.hpp"


//raylib is only included in Renderer.cpp, so nothing else depends on it
class Renderer{
    private:
        int width;
        int height;
        World& world;

    public:
        Renderer(int wi,int hei,World& worl);
        ~Renderer();

        bool isOpen();
        void draw();
        float deltaTime();
};
