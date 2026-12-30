#include "physics/RigidBody.h"
#include "physics/PhysicsWorld.h"
#include<iostream>
#include<iomanip>

using namespace std;

void runExperiment(int frequency, double bodyMass, glm::dvec3 pos, glm::dvec3 vel, glm::dvec3 persistentForce){
    RigidBody body(bodyMass);

    double inverseBodyMass = body.getInverseMass();

    body.setPosition(pos);
    body.setVelocity(vel);
    body.addPersistentForce(persistentForce);

    PhysicsWorld world;
    world.addBody(body);
    world.addBody(body);
    world.addBody(body);

    double frameDeltaTime = 1.0/frequency;

    for(int i = 0; i<frequency; i++){
        world.update(frameDeltaTime);
    }

    //world.update(0.002);

    glm::dvec3 position = body.getPosition();
    glm::dvec3 velocity = body.getVelocity();
    glm::dvec3 acceleration = body.getAcceleration();

    cout << "\n========== " << frequency << " Hz ==========" << endl;

    cout << fixed << setprecision(8);

    cout << "Frame Duration: " << frameDeltaTime << " s" << endl;

    cout << "Acceleration: "
        << acceleration.x << ", "
        << acceleration.y << ", "
        << acceleration.z << endl;

    cout << "Velocity: "
        << velocity.x << ", "
        << velocity.y << ", "
        << velocity.z << endl;

    cout << "Position: "
        << position.x << ", "
        << position.y << ", "
        << position.z << endl;
}

void multipleBodyExperiment(){
    RigidBody body1(1.0);
    RigidBody body2(2.0);
    RigidBody body3(5.0);

    body1.setPosition({0.0, 0.0, 10.0});
    body2.setPosition({0.0, 0.0, 20.0});
    body3.setPosition({0.0, 0.0, 30.0});

    body1.setVelocity({0.0, 0.0, 0.0});
    body2.setVelocity({0.0, 0.0, 0.0});
    body3.setVelocity({0.0, 0.0, 0.0});

    PhysicsWorld world;

    world.addBody(body1);
    world.addBody(body2);
    world.addBody(body3);

    double frameDeltaTime = 1.0/60;

    for(int i = 0; i<60; i++){
        world.update(frameDeltaTime);
    }

    glm::dvec3 position1 = body1.getPosition();
    glm::dvec3 velocity1 = body1.getVelocity();
    glm::dvec3 acceleration1 = body1.getAcceleration();

    glm::dvec3 position2 = body2.getPosition();
    glm::dvec3 velocity2 = body2.getVelocity();
    glm::dvec3 acceleration2 = body2.getAcceleration();

    glm::dvec3 position3 = body3.getPosition();
    glm::dvec3 velocity3 = body3.getVelocity();
    glm::dvec3 acceleration3 = body3.getAcceleration();

    cout << fixed << setprecision(8);

    cout<<"Body1:"<<endl;
    cout<<"Position:"<<position1.x<<", "<<position1.y<<", "<<position1.z<<endl;
    cout<<"Velocity: "<<velocity1.x<<", "<<velocity1.y<<", "<<velocity1.z<<endl;
    cout<<"Acc: "<<acceleration1.x<<", "<<acceleration1.y<<", "<<acceleration1.z<<endl;

    cout<<"Body2"<<endl;
    cout<<"Position:"<<position2.x<<", "<<position2.y<<", "<<position2.z<<endl;
    cout<<"Velocity: "<<velocity2.x<<", "<<velocity2.y<<", "<<velocity2.z<<endl;
    cout<<"Acc: "<<acceleration2.x<<", "<<acceleration2.y<<", "<<acceleration2.z<<endl;

    cout<<"Body3:"<<endl;
    cout<<"Position:"<<position3.x<<", "<<position3.y<<", "<<position3.z<<endl;
    cout<<"Velocity: "<<velocity3.x<<", "<<velocity3.y<<", "<<velocity3.z<<endl;
    cout<<"Acc: "<<acceleration3.x<<", "<<acceleration3.y<<", "<<acceleration3.z<<endl;
}

int main(){
    // runExperiment(60, 1.0, {0.0, 0.0, 10.0}, {0.0, 0.0, 0.0});
    runExperiment(60, 2.0, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, {10.0, 0.0, 0.0});
    // runExperiment(60, 5.0, {0.0, 0.0, 30.0}, {0.0, 0.0, 0.0});

    //multipleBodyExperiment();


    

    return 0;
}


// int main(){

//     RigidBody body(2.0);

//     body.setPosition({0.0, 0.0, 0.0});
//     body.setVelocity({0.0, 0.0, 0.0});

//     PhysicsWorld world;
//     world.addBody(body);

//     double frameDeltaTime = 1.0 / 60.0;

//     // Stage 1: Apply persistent force for 0.5 seconds
//     body.addPersistentForce({10.0, 0.0, 0.0});

//     for(int i = 0; i < 30; i++){
//         world.update(frameDeltaTime);
//     }

//     // Stage 2: Remove persistent force
//     body.removePersistentForce({10.0, 0.0, 0.0});

//     for(int i = 0; i < 30; i++){
//         world.update(frameDeltaTime);
//     }

//     // Display final state
//     glm::dvec3 position = body.getPosition();
//     glm::dvec3 velocity = body.getVelocity();
//     glm::dvec3 acceleration = body.getAcceleration();

//     cout << fixed << setprecision(8);

//     cout << "Final Position: "
//          << position.x << ", "
//          << position.y << ", "
//          << position.z << endl;

//     cout << "Final Velocity: "
//          << velocity.x << ", "
//          << velocity.y << ", "
//          << velocity.z << endl;

//     cout << "Final Acceleration: "
//          << acceleration.x << ", "
//          << acceleration.y << ", "
//          << acceleration.z << endl;

//     return 0;
// }
