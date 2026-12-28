#pragma once

struct Vec2{
    float x;
    float y;

    void operator+=(const Vec2& speed) {x+= speed.x;y+= speed.y;}
    void operator-=(const Vec2& speed) {x-= speed.x;y-= speed.y;}
    Vec2 operator*(const float scalar) const {return {x*scalar,y*scalar};}
    Vec2 operator*(const Vec2& scalar) const {return {x*scalar.x,y*scalar.y};}
    
};


class Agent{
    public:
        Vec2 position;
        Vec2 velocity;
        float size = 2;

        float energy;



       


        Agent(float x,float y,float s,float e){
            position.x = x;
            position.y = y;
            size = s;
            energy = e;
            velocity = {0,0};
        }

        void sense(){}

        void think(){}

        void act(float dt){
            velocity = {200,100};

            energy -= 10 * dt;
            
        }

        void reproduce(const Agent& partner); //not written yet
};
