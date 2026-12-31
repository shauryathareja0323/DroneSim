#pragma once
#include<glm/gtc/quaternion.hpp>
#include <glm/glm.hpp>

class RigidBody{
public:

    explicit RigidBody(double mass);

    void applyForce(const glm::dvec3& force);
    void addPersistentForce(const glm::dvec3& force);
    void applyGravity(const glm::dvec3& gravity);
    void removePersistentForce(const glm::dvec3& force);
    void clearPersistentForces();
    void clearForces();

    void integrate(double deltaTime);

    void setPosition(const glm::dvec3& position);
    void setVelocity(const glm::dvec3& velocity);

    double getMass() const;
    double getInverseMass() const;

    glm::dvec3 getAccumulatedForce() const;
    glm::dvec3 getPosition() const;
    glm::dvec3 getVelocity() const;
    glm::dvec3 getAcceleration() const;
    
private:
    double mass;
    double inverseMass;

    glm::dvec3 position{0.0};
    glm::dvec3 velocity{0.0};
    glm::dvec3 acceleration{0.0};
    glm::dvec3 persistentForce{0.0};
    glm::dvec3 accumulatedForce{0.0};
    glm::dquat orientation {1.0, 0.0, 0.0, 0.0};
    glm::dvec3 angularVelocity {0.0};
    glm::dvec3 angularAcceleration {0.0};
    glm::dmat3 inertiaTensor {0.0};
    glm::dmat3 inverseInertiaTensor {0.0};

    
};