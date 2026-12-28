#pragma once

#include "Agent.hpp"
#include <vector>
#include "Terrain.hpp"
class World{
    private:
        std::vector<Agent> agents;
        Terrain terrain;

        
        
    public:
        Vec2 worldDimension;
        World(float worldHeight,float worldWidth,float spacing):terrain(worldHeight,worldWidth,spacing){
            worldDimension = {worldWidth,worldHeight};
        }
        void step(float dt){
            for(auto ag = agents.begin(); ag!= agents.end();){
                ag->sense();
                ag->think();
                ag->act(dt);
                
                ag->position += ag->velocity * dt;



                if(!terrain.isLand(ag->position.x,ag->position.y)){
                    ag-> energy -= 20 * dt;
                }
                if(ag->energy <= 0){
                    ag = agents.erase(ag);
                }else{
                    ++ag;
                }
            }
        }

        void addAgent(Agent agent){
            agents.push_back(agent);
        }

        std::vector<Agent> getAgents() const {
          return agents;
        }

        const Terrain& getTerrain() const{
            return terrain;
        }
};
