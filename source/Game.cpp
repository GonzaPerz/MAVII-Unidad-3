#include "Game.h"

Game::Game() {
    InitWindow(1000, 600, "Unidad 3");
    SetTargetFPS(60);

    b2Vec2 gravity(0.0f, 30.0f);
    world = new b2World(gravity);
    mechanism = new Mechanism(world);
}

Game::~Game() {
    delete mechanism;
    delete world;
    CloseWindow();
}

void Game::Run() {
    while (!WindowShouldClose()) {
        Update();
        Draw();
    }
}

void Game::Update() {
    // Al presionar ESPACIO se suelta una caja en el centro arriba
    if (IsKeyPressed(KEY_SPACE)) {
        mechanism->SpawnBox(500.0f, 50.0f);
    }

    world->Step(1.0f / 60.0f, 8, 3);
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    mechanism->Draw();

    DrawText("Mecanismo: Puente Colgante (Opcion 1)", 20, 20, 20, DARKGRAY);
    DrawText("Joints utilizados: Revolute Joint y Distance Joint", 20, 50, 18, GRAY);
    DrawText("ESPACIO: Soltar caja sobre el puente", 20, 80, 18, RED);

    EndDrawing();
}