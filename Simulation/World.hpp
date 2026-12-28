#pragma once

#include "Agent.hpp"
#include <vector>


class World{
    private:
        std::vector<Agent> agents;

    public:
        void step(float dt);
        void addAgent(Agent agent);
        std::vector<Vec2> getAgentspos() const;
};
