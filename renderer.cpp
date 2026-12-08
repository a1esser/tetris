#include "renderer.hpp"

const int hide_rows = 2;
const int scale = 50;
static const Color colors[7] = { PURPLE, GREEN, RED, BLUE, ORANGE, SKYBLUE, YELLOW };

Color getColor(int type) {
    return colors[type - 1];
}

void Renderer::draw(const Game& game) {
    drawField(game.getField());
    drawFigure(game.getCurrentFigure());
    drawNextFigure(game.getNextFigure());
    drawInfo(game);
}

void Renderer::drawField(const Field& field) {
    for (int i = hide_rows; i < field.getHeight(); i++) {
        for (int j = 0; j < field.getWidth(); j++) {
            int x = 100 + j * scale;
            int y = 50 + (i - hide_rows) * scale;
            if (field.getCell(i, j) != 0) {
                DrawRectangle(x, y, scale, scale, getColor(field.getCell(i, j)));
            }
            DrawRectangleLines(x, y, scale, scale, GRAY);
        }
    }
}

void Renderer::drawFigure(const Figure& figure) {
    const int (*shape)[4] = figure.getShape();
    for (int i = 0; i < 4; i ++) {
        for (int j = 0; j < 4; j ++) {
            int x = 100 + (figure.getX() + j) * scale;
            int y = 50 + (figure.getY() + i - hide_rows) * scale;
            if (shape[i][j] == 1 && figure.getY() + i >= hide_rows) {
                DrawRectangle(x, y, scale, scale, getColor(figure.getType()));
            }
        }
    }
}

void Renderer::drawNextFigure(const Figure& figure) {
    const int (*shape)[4] = figure.getShape();
    int cell = 30;
    int preview_x = 700;
    int preview_y = 200;
    DrawText("Next:", preview_x, preview_y - 40, 30, WHITE);
    for (int i = 0; i < 4; i ++) {
        for (int j = 0; j < 4; j ++) {
            int x = preview_x + j * cell;
            int y = preview_y + i * cell;
            if (shape[i][j] == 1) {
                DrawRectangle(x, y, cell, cell, getColor(figure.getType()));
            }
        }
    }
}

void Renderer::drawInfo(const Game& game) {
    int score = game.getScore();
    int level = game.getLevel();
    DrawText(TextFormat("Score: %d", score), 700, 50, 30, WHITE );
    DrawText(TextFormat("Level: %d", level), 700, 85, 30, WHITE );
    int fieldW = game.getField().getWidth() * scale;
    int fieldH = (game.getField().getHeight() - hide_rows) * scale;
    int center_x = 100 + fieldW / 2;
    int center_y = 50 + fieldH / 2;
    if (game.isGameOver()) {
        DrawRectangle(100, 50, fieldW, fieldH, Fade(BLACK, 0.6f));
        int text_1 = MeasureText("GAME OVER", 50);
        DrawText("GAME OVER", center_x - text_1 / 2, center_y - 25, 50, WHITE);
        int text_2 = MeasureText("Press R to restart", 24);
        DrawText("Press R to restart", center_x - text_2 / 2, center_y + 40, 24, WHITE);
    }else if (game.isPaused()) {
        DrawRectangle(100, 50, fieldW, fieldH, Fade(BLACK, 0.6f));
        int text_1 = MeasureText("PAUSED", 50);
        DrawText("PAUSED", center_x - text_1 / 2, center_y - 25, 50, WHITE);
        int text_2 = MeasureText("Press P to continue", 24);
        DrawText("Press P to continue", center_x - text_2 / 2, center_y + 40, 24, WHITE);
    }
}

