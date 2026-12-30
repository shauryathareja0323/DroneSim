#include "physics/RigidBody.h"
#include<cmath>
#include<stdexcept>

RigidBody::RigidBody(double mass){
    if(mass < 0 || !std::isfinite(mass)){
        throw std::invalid_argument("Mass must be finite and non-negative");
    }

    this->mass = mass;

    if(mass == 0.0){
        inverseMass = 0.0;
    }

    else{
        inverseMass = 1/mass;
    }
}

void RigidBody::applyForce(const glm::dvec3& force){
    if(inverseMass == 0.0){
        return;
    }

    accumulatedForce += force;
}

void RigidBody::setPosition(const glm::dvec3& position){
    this->position = position;
}

void RigidBody::setVelocity(const glm::dvec3& velocity){
    this->velocity = velocity;
}

void RigidBody::applyGravity(const glm::dvec3& gravity){
    applyForce(gravity * mass);
}

void RigidBody::addPersistentForce(const glm::dvec3& force){
    if(inverseMass == 0.0){
        return;
    }

    persistentForce += force;
}   

void RigidBody::removePersistentForce(const glm::dvec3& force){
    if(inverseMass == 0.0){
        return;
    }

    persistentForce -= force;
}

void RigidBody::clearForces(){
    accumulatedForce = {0.0, 0.0, 0.0};
}

void RigidBody::clearPersistentForces(){
    persistentForce = {0.0, 0.0, 0.0};
}

double RigidBody::getMass() const{
    return mass;
}

double RigidBody::getInverseMass() const{
    return inverseMass;
}

glm::dvec3 RigidBody::getAccumulatedForce() const{
    return accumulatedForce;
}

void RigidBody::integrate(double deltaTime){
    if(deltaTime <= 0 || !std::isfinite(deltaTime)){
        throw std::invalid_argument("Delta time must be positive and finite");
    }

    if(inverseMass == 0){
        return;
    }

    acceleration = (getAccumulatedForce() + persistentForce) * inverseMass;

    velocity = velocity + (acceleration * deltaTime);

    position = position + (velocity * deltaTime);
}

glm::dvec3 RigidBody::getAcceleration() const{
    return acceleration;
}

glm::dvec3 RigidBody::getVelocity() const{
    return velocity;
}

glm::dvec3 RigidBody::getPosition() const{
    return position;
}
