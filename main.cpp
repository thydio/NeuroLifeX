#include <iostream>
#include "Agent.hpp"
#include "Renderer.hpp"
#include "World.hpp"

#include <vector>

using namespace std;


int main(void){
    


    World w(3000,4000,100);
    Renderer r(1920,1080,w);

    

    w.addAgent(Agent(500, 500, 20,100));
w.addAgent(Agent(700, 500, 40,100));
w.addAgent(Agent(900, 500, 80,100));
    const float fixedDt = 1.0f/60.0f;

    float accumulator = 0;
    while(r.isOpen()){

        float frameTime = r.deltaTime();   // your wrapper around GetFrameTime()
        if (frameTime > 0.25f) frameTime = 0.25f;   // cap long freezes

        accumulator += frameTime;          // pour real time in

        while (accumulator >= fixedDt) {   // enough for a full step?
             w.step(fixedDt);
             accumulator -= fixedDt;        // take one step's worth out
        }
        r.draw();
    }



    return 0;
}