#ifndef TETRIS_RENDERER_HPP
#define TETRIS_RENDERER_HPP

#include "game.hpp"
#include "raylib.h"

class Renderer {
public:
    void draw(const Game& game);
    void drawLobby(const Game& game);

private:
    void drawField(const Field& field);
    void drawFigure(const Figure& figure);
    void drawNextFigure(const Figure& figure);
    void drawInfo(const Game& game);
};


#endif
