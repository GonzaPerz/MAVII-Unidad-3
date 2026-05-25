#include "Mechanism.h"

Mechanism::Mechanism(b2World* world) : physicsWorld(world) {
    plankWidth = 80.0f;
    plankHeight = 15.0f;
    int numPlanks = 10;

    // Se crean los anclajes
    b2BodyDef anchorDef;
    anchorDef.type = b2_staticBody;

    anchorDef.position.Set(100.0f, 400.0f);
    b2Body* leftAnchor = physicsWorld->CreateBody(&anchorDef);

    anchorDef.position.Set(900.0f, 400.0f);
    b2Body* rightAnchor = physicsWorld->CreateBody(&anchorDef);

    anchorDef.position.Set(340.0f, 150.0f);
    b2Body* topLeftAnchor = physicsWorld->CreateBody(&anchorDef);

    anchorDef.position.Set(660.0f, 150.0f);
    b2Body* topRightAnchor = physicsWorld->CreateBody(&anchorDef);

    anchors.push_back(leftAnchor);
    anchors.push_back(rightAnchor);
    anchors.push_back(topLeftAnchor);
    anchors.push_back(topRightAnchor);

    // Se crea los segmentos del puente
    b2PolygonShape plankShape;
    plankShape.SetAsBox(plankWidth / 2.0f, plankHeight / 2.0f);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &plankShape;
    fixtureDef.density = 1.0f;
    fixtureDef.friction = 0.5f;
    fixtureDef.restitution = 0.1f;

    for (int i = 0; i < numPlanks; i++) {
        b2BodyDef bodyDef;
        bodyDef.type = b2_dynamicBody;
        bodyDef.position.Set(140.0f + (i * plankWidth), 400.0f);
        b2Body* plank = physicsWorld->CreateBody(&bodyDef);
        plank->CreateFixture(&fixtureDef);
        planks.push_back(plank);
    }

    // Unir los segmentos con Revolute Joints
    b2RevoluteJointDef revoluteDef;

    b2Vec2 anchorLeft(100.0f, 400.0f);
    revoluteDef.Initialize(leftAnchor, planks[0], anchorLeft);
    b2RevoluteJoint* joint1 = (b2RevoluteJoint*)physicsWorld->CreateJoint(&revoluteDef);
    revoluteJoints.push_back(joint1);

    for (int i = 0; i < numPlanks - 1; i++) {
        b2Vec2 jointPos(140.0f + (i * plankWidth) + (plankWidth / 2.0f), 400.0f);
        revoluteDef.Initialize(planks[i], planks[i + 1], jointPos);
        b2RevoluteJoint* jointN = (b2RevoluteJoint*)physicsWorld->CreateJoint(&revoluteDef);
        revoluteJoints.push_back(jointN);
    }

    b2Vec2 anchorRight(900.0f, 400.0f);
    revoluteDef.Initialize(planks[numPlanks - 1], rightAnchor, anchorRight);
    b2RevoluteJoint* jointLast = (b2RevoluteJoint*)physicsWorld->CreateJoint(&revoluteDef);
    revoluteJoints.push_back(jointLast);

    // Cables con Distance Joints
    b2DistanceJointDef distanceDef;

    distanceDef.Initialize(topLeftAnchor, planks[2], topLeftAnchor->GetPosition(), planks[2]->GetPosition());
    physicsWorld->CreateJoint(&distanceDef);
    cables.push_back({ topLeftAnchor, planks[2] });

    distanceDef.Initialize(topRightAnchor, planks[7], topRightAnchor->GetPosition(), planks[7]->GetPosition());
    physicsWorld->CreateJoint(&distanceDef);
    cables.push_back({ topRightAnchor, planks[7] });
}

// Metodo para generar las cajas
void Mechanism::SpawnBox(float x, float y) {
    b2BodyDef boxDef;
    boxDef.type = b2_dynamicBody;
    boxDef.position.Set(x, y);
    b2Body* box = physicsWorld->CreateBody(&boxDef);

    b2PolygonShape boxShape;
    boxShape.SetAsBox(25.0f, 25.0f);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &boxShape;
    fixtureDef.density = 2.0f; // Se hace mas pesada para que hunda el puente
    fixtureDef.friction = 0.5f;
    fixtureDef.restitution = 0.2f;

    box->CreateFixture(&fixtureDef);
    boxes.push_back(box);
}

void Mechanism::Draw() {
    // Dibujar cables
    for (const auto& cable : cables) {
        b2Vec2 posA = cable.anchor->GetPosition();
        b2Vec2 posB = cable.plank->GetPosition();
        DrawLineEx({ posA.x, posA.y }, { posB.x, posB.y }, 3.0f, GRAY);
    }

    // Dibujar anclajes
    for (size_t i = 2; i < anchors.size(); i++) {
        b2Vec2 pos = anchors[i]->GetPosition();
        DrawRectangle(pos.x - 15, pos.y - 15, 30, 30, DARKGRAY);
    }
    for (size_t i = 0; i < 2; i++) {
        b2Vec2 pos = anchors[i]->GetPosition();
        DrawRectangle(pos.x - 20, pos.y - 20, 40, 40, DARKGRAY);
    }

    // Dibujar tablones
    for (b2Body* plank : planks) {
        b2Vec2 pos = plank->GetPosition();
        float angle = plank->GetAngle() * RAD2DEG;

        Rectangle rect = { pos.x, pos.y, plankWidth, plankHeight };
        Vector2 origin = { plankWidth / 2.0f, plankHeight / 2.0f };

        // Fondo
        DrawRectanglePro(rect, origin, angle, BROWN);

        // Bordes
        b2Fixture* fixture = plank->GetFixtureList();
        b2PolygonShape* shape = (b2PolygonShape*)fixture->GetShape();
        b2Transform transform = plank->GetTransform();

        for (int j = 0; j < 4; j++) {
            b2Vec2 v1 = b2Mul(transform, shape->m_vertices[j]);
            b2Vec2 v2 = b2Mul(transform, shape->m_vertices[(j + 1) % 4]);
            DrawLineEx({ v1.x, v1.y }, { v2.x, v2.y }, 2.0f, BLACK);
        }
    }

    // Dibujar las cajas que caen
    for (b2Body* box : boxes) {
        b2Vec2 pos = box->GetPosition();
        float angle = box->GetAngle() * RAD2DEG;

        Rectangle rect = { pos.x, pos.y, 50.0f, 50.0f };
        Vector2 origin = { 25.0f, 25.0f };

        DrawRectanglePro(rect, origin, angle, ORANGE);

        b2Fixture* fixture = box->GetFixtureList();
        b2PolygonShape* shape = (b2PolygonShape*)fixture->GetShape();
        b2Transform transform = box->GetTransform();

        for (int j = 0; j < 4; j++) {
            b2Vec2 v1 = b2Mul(transform, shape->m_vertices[j]);
            b2Vec2 v2 = b2Mul(transform, shape->m_vertices[(j + 1) % 4]);
            DrawLineEx({ v1.x, v1.y }, { v2.x, v2.y }, 2.0f, BLACK);
        }
    }

    // Dibujar bisagras
    for (b2RevoluteJoint* joint : revoluteJoints) {
        b2Vec2 currentPos = joint->GetAnchorA();
        DrawCircle(currentPos.x, currentPos.y, 4.0f, RED);
    }
}