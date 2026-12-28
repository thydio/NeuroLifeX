#include "Agent.hpp"

Agent::Agent(float x,float y){
    position.x = x;
    position.y = y;

    velocity = {0,0};
}

void Agent::sense(){}

void Agent::think(){}

void Agent::act(float dt){
    velocity = {200,0};
}
