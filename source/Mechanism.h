#ifndef MECHANISM_H
#define MECHANISM_H

#include "raylib.h"
#include <box2d.h>
#include <vector>

struct SuspensionCable {
    b2Body* anchor;
    b2Body* plank;
};

class Mechanism {
public:
    Mechanism(b2World* world);
    void SpawnBox(float x, float y);
    void Draw();

private:
    b2World* physicsWorld;
    std::vector<b2Body*> planks;
    std::vector<b2Body*> anchors;
    std::vector<SuspensionCable> cables;
    std::vector<b2RevoluteJoint*> revoluteJoints;

    // Lista para guardar las cajas que se van soltando
    std::vector<b2Body*> boxes;

    float plankWidth;
    float plankHeight;
};

#endif