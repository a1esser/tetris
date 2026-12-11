#ifndef TETRIS_RENDERER_HPP
#define TETRIS_RENDERER_HPP

#include "game.hpp"
#include "raylib.h"

class Renderer {
public:
    void draw(const Game& game, int currentRecord, int newRecord);
    void drawLobby(const Game& game, int currentRecord);

private:
    void drawField(const Field& field);
    void drawFigure(const Figure& figure);
    void drawFallFigure(const Figure& figure, const Field& field);
    void drawNextFigure(const Figure& figure);
    void drawInfo(const Game& game, int currentRecord, int newRecord);
};


#endif
