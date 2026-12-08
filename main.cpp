#include <iostream>
#include <algorithm>

#include "shapes.hpp"
#include "figure.hpp"
#include "field.hpp"
#include "game.hpp"
#include "renderer.hpp"

#include "raylib.h"

int main() {
    Game game;
    Renderer renderer;
    double fallTimer = 0;

    InitWindow(1000, 1200, "Tetris");
    SetTargetFPS(120);

    while (!WindowShouldClose()) {
        double interval = game.getFallInterval();

        if (IsKeyPressed(KEY_LEFT)) {
            game.moveLeft();
        }
        if (IsKeyPressed(KEY_RIGHT)) {
            game.moveRight();
        }
        if (IsKeyPressed(KEY_UP)) {
            game.rotateFigure();
        }
        if (IsKeyDown(KEY_DOWN)) {
            interval = std::min(interval, 0.05);
        }
        if (IsKeyPressed(KEY_P)) {
            game.pause();
        }
        if (IsKeyPressed(KEY_R)) {
            game.restart();
            fallTimer = 0;
        }

        if (!game.isPaused() && !game.isGameOver()) {
            fallTimer += GetFrameTime();
        }
        if (fallTimer >= interval) {
            game.update();
            fallTimer = 0;
        }

        BeginDrawing();
        ClearBackground(BLACK);
        renderer.draw(game);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
