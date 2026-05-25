#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include <box2d.h>
#include "Mechanism.h"

class Game {
public:
    Game();
    ~Game();
    void Run();

private:
    void Update();
    void Draw();

    b2World* world;
    Mechanism* mechanism;
};

#endif