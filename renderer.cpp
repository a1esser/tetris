#include "renderer.hpp"

void Renderer::drawField(const Field& field) {
    for (int i = 0; i < field.getHeight(); i++) {
        for (int j = 0; j < field.getWidth(); j++) {
            int x = 100 + j * 30;
            int y = 50 + i * 30;
            if (field.getCell(i, j) == 1) {
                DrawRectangle(x, y, 30, 30, RED);
            }
            DrawRectangleLines(x, y, 30, 30, GRAY);
        }
    }
}

void Renderer::drawFigure(const Figure& figure) {
    const int (*shape)[4] = figure.getShape();
    for (int i = 0; i < 4; i ++) {
        for (int j = 0; j < 4; j ++) {
            int x = figure.getX() + j * 30;
            int y = figure.getY() + i * 30;
            if (shape[i][j] == 1) {
                DrawRectangle(x, y, 30, 30, RED);
            }
        }
    }
}

void Renderer::draw(const Game& game) {
    drawField(game.getField());
    drawFigure(game.getCurrentFigure());
}
