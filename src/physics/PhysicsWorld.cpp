#include "physics/PhysicsWorld.h"
#include<algorithm>
#include<stdexcept>
#include<cmath>

PhysicsWorld::PhysicsWorld() : fixedTimeStep(0.002), accumulator(0.0), maxSubsteps(10){

}

void PhysicsWorld::addBody(RigidBody& body){
    auto it = std::find(bodies.begin(), bodies.end(), &body);
    
    if(it == bodies.end()){
        bodies.push_back(&body);
    }
}

void PhysicsWorld::step(){
    for(auto body: bodies){
        body->applyGravity(gravity);
        body->integrate(fixedTimeStep);
        body->clearForces();
    }
}

void PhysicsWorld::update(double frameDeltaTime){
    if(frameDeltaTime < 0 || !std::isfinite(frameDeltaTime)){
        throw std::invalid_argument("Frame Delta Time should be non-negative and finite");
    }
    accumulator += frameDeltaTime;

    const double epsilon = 1e-12; //We are adding this becaus the update function sometimes skip the last step in case of 60Hz test.

    int steps = 0;

    while(accumulator + epsilon >= fixedTimeStep && steps < maxSubsteps){
        PhysicsWorld::step();
        accumulator -= fixedTimeStep;
        steps++;

        if(accumulator < 0 && accumulator > -epsilon){
            accumulator = 0.0;
        }
    }

    if(steps == maxSubsteps && accumulator >= fixedTimeStep){
        accumulator = std::fmod(accumulator, fixedTimeStep);
    }
}