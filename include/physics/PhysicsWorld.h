#pragma once
#include "physics/RigidBody.h"
#include <vector>

class PhysicsWorld{
public:
    PhysicsWorld();

    void addBody(RigidBody& body);
    void update(double frameDeltaTime);

private:
    void step();

    double fixedTimeStep;
    double accumulator;
    int maxSubsteps;



    std::vector<RigidBody*> bodies;
    glm::dvec3 gravity {0.0, 0.0, -9.81};
    
};