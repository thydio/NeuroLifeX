#include "World.hpp"

void World::step(float dt){
    for(auto ag = agents.begin(); ag!= agents.end();++ag){
        ag->sense();
        ag->think();
        ag->act(dt);

        ag->position += ag->velocity * dt;
    }
}

void World::addAgent(Agent agent){
    agents.push_back(agent);
}

std::vector<Vec2> World::getAgentspos() const {
    std::vector<Vec2> poss;

    for(auto ag = agents.begin(); ag != agents.end(); ++ag){
        poss.push_back({(*ag).position.x,(*ag).position.y});
    }

    return poss;
}
