#include <iostream>
#include <algorithm>

#include "src/game.hpp"
#include "src/renderer.hpp"
#include "src/bestscore.hpp"

#include "raylib.h"
#include "src/background.h"

enum class State { Lobby, Playing };

int main() {
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(670, 800, "Tetris");
    SetTargetFPS(120);
    SetExitKey(KEY_NULL);

    // For Build on Windows
    Image img = { BACKGROUND_DATA, BACKGROUND_WIDTH, BACKGROUND_HEIGHT, 1, BACKGROUND_FORMAT };
    const Texture2D background = LoadTextureFromImage(img);

    // const Texture2D background = LoadTexture("../src/background.png");

    {
        Game game;
        Renderer renderer;
        State state = State::Lobby;
        bool shouldExit = false;
        double fallTimer = 0;
        double softDropTimer = 0;
        int bestScore = loadBestScore("../src/best.txt");
        int previousRecord = bestScore;


        while (!shouldExit && !WindowShouldClose()) {
            if (state == State::Lobby) {
                if (IsKeyPressed(KEY_ENTER)) {
                    previousRecord = bestScore;
                    game.restart();
                    fallTimer = 0;
                    state = State::Playing;
                }
                if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_ESCAPE)) {
                    shouldExit = true;
                }
            } else {
                double interval = game.getFallInterval();

                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) game.moveLeft();

                if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) game.moveRight();

                if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) game.rotateFigure();

                if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
                    softDropTimer += GetFrameTime();
                    if (softDropTimer >= 0.05) {
                        game.softDrop();
                        softDropTimer = 0;
                    }
                } else {
                    softDropTimer = 0;
                }

                if (IsKeyPressed(KEY_SPACE)) {
                    game.hardDrop();
                    fallTimer = 0;
                }

                if (IsKeyPressed(KEY_P)) game.pause();

                if (IsKeyPressed(KEY_R)) {
                    updateBestScore(game, bestScore);
                    previousRecord = bestScore;
                    game.restart();
                    fallTimer = 0;
                }
                if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_ESCAPE)) {
                    updateBestScore(game, bestScore);
                    state = State::Lobby;
                }

                if (!game.isPaused() && !game.isGameOver()) {
                    fallTimer += GetFrameTime();
                    if (fallTimer >= interval) {
                        game.update();
                        fallTimer = 0;
                    }
                }

                if (game.isGameOver()) {
                    updateBestScore(game, bestScore);
                }
            }

            BeginDrawing();
            ClearBackground(BLACK);
            DrawTexture(background, 0, 0, GRAY);

            if (state == State::Lobby) renderer.drawLobby(game, bestScore);
            else                       renderer.draw(game, previousRecord, game.getScore());
            EndDrawing();
        }
    }

    UnloadTexture(background);
    CloseWindow();
    return 0;
}
