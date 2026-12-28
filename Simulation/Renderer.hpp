#pragma once

#include "World.hpp"

#define Matrix rlMatrix
#include "raylib.h"
#undef Matrix
class Renderer{
    private:
        int width;
        int height;
        World& world;
        Texture2D map;

        Camera2D camera;
    public:


        Renderer(int wi,int hei,World& worl): width(wi),height(hei),world(worl){
            InitWindow(width,height,"NeuroLifeX");
            SetTargetFPS(60);

            //target = the world point we look at, offset = where it sits on screen (the middle)
            camera.offset = {width/2.0f,height/2.0f};
            camera.target = {width/2.0f,height/2.0f};
            camera.rotation = 0;
            camera.zoom = 1;

            int w = world.worldDimension.x;
            int h = world.worldDimension.y;


            Image img = GenImageColor(w,h,BLUE);
            for(int y = 0; y < h; y++){
                for(int x = 0;x < w; x ++){
                    if(world.getTerrain().isLand(x,y)){
                        ImageDrawPixel(&img,x,y,GREEN);
                    }
                }
            }

            map = LoadTextureFromImage(img);
            UnloadImage(img);
        }

        ~Renderer(){
            UnloadTexture(map);
            CloseWindow();
            
        }
        //RTS style: push the mouse against a window edge to scroll that way
        void Pan(){
            if(!IsWindowFocused() || !IsCursorOnScreen()) return;

            const float edge = 40; //how close to the edge (in pixels) counts
            float speed = 1000*GetFrameTime()/camera.zoom; //same speed on screen at every zoom level
            Vector2 mouse = GetMousePosition();

            if(mouse.x > width - edge) camera.target.x += speed;
            if(mouse.x < edge) camera.target.x -= speed;
            if(mouse.y < edge) camera.target.y -= speed;
            if(mouse.y > height - edge) camera.target.y += speed;
        }

        void Zoom(){
            camera.zoom *= 1 + GetMouseWheelMove()*0.1f; //each wheel notch is 10%

            if(camera.zoom < 0.2f) camera.zoom = 0.2f;
            if(camera.zoom > 5) camera.zoom = 5;
        }

        //keeps the view inside the world, one axis at a time
        //target is the MIDDLE of the view, so it must stay half a view away from both edges
        float clampAxis(float target,float viewSize,float worldSize){
            float half = viewSize/2;

            if(viewSize >= worldSize) return worldSize/2; //zoomed out past the world: center it
            if(target < half) return half;
            if(target > worldSize - half) return worldSize - half;
            return target;
        }

        void ClampCamera(){
            camera.target.x = clampAxis(camera.target.x,width/camera.zoom,world.worldDimension.x);
            camera.target.y = clampAxis(camera.target.y,height/camera.zoom,world.worldDimension.y);
        }

        bool isOpen(){
            return !WindowShouldClose();
        }

        void draw(){

            Pan();
            Zoom();
            ClampCamera(); //after Zoom, because zooming changes how much we see
            BeginDrawing();

            ClearBackground(WHITE);

            //everything between Begin and End is in world coordinates
            BeginMode2D(camera);
            DrawTextureEx(map,{0,0},0,1,WHITE);

            auto agents = world.getAgents();
            for(auto agg = agents.begin();agg != agents.end(); ++ agg){
                DrawCircle((*agg).position.x,(*agg).position.y,(*agg).size,RED);
            }
            EndMode2D();

            EndDrawing();
        }

        float deltaTime(){
            return GetFrameTime();
        }

        
};
