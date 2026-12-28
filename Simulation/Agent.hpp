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

        Agent(float x,float y);

        void sense();
        void think();
        void act(float dt);

        void reproduce(const Agent& partner); //not written yet
};
