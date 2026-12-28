#include "Renderer.hpp"
#include "raylib.h"

Renderer::Renderer(int wi,int hei,World& worl): width(wi),height(hei),world(worl){
    InitWindow(width,height,"NeuroLifeX");
    SetTargetFPS(60);
}

Renderer::~Renderer(){
    CloseWindow();
}

bool Renderer::isOpen(){
    return !WindowShouldClose();
}

void Renderer::draw(){
    BeginDrawing();

    ClearBackground(WHITE);
    auto positions = world.getAgentspos();
    for(auto agg = positions.begin();agg != positions.end(); ++ agg){
        DrawCircle((*agg).x,(*agg).y,100,GREEN);
    }
    EndDrawing();
}

float Renderer::deltaTime(){
    return GetFrameTime();
}
