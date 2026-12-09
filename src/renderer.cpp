#include "renderer.hpp"

const int hide_rows = 2;
const int scale = 35;
const int mv_x = 50;
const int mv_y = 50;
static const Color colors[7] = { PURPLE, GREEN, RED, BLUE, ORANGE, SKYBLUE, YELLOW };

Color getColor(int type) {
    return colors[type - 1];
}

void Renderer::drawLobby(const Game& game) {
    int center_y = game.getField().getHeight() * scale / 2;

    const char* letters[] = {"T", "E", "T", "R", "I", "S"};
    Color colors[] = {RED, ORANGE, YELLOW, GREEN, SKYBLUE, PURPLE};

    int totalWidth = MeasureText("TETRIS", 80);
    int current_x = (670 - totalWidth) / 2;

    for (int i = 0; i < 6; i++) {
        DrawText(letters[i], current_x, center_y - 100, 80, colors[i]);
        current_x += MeasureText(letters[i], 80) + 80 / 10;
    }

    DrawText(TextFormat("Enter - Play"), (670 - MeasureText("Enter - Play", 40)) / 2, center_y, 40, GREEN);
    DrawText(TextFormat("Q - Exit"), (670 - MeasureText("Q - Exit", 40)) / 2, center_y + 50, 40, RED);

    int maxWidth = MeasureText("Enter - Play", 40);
    int padding_x = 30;
    int padding_y = 20;

    Rectangle menuBox = {
        (670 - maxWidth) / 2.0f - padding_x,
        (float)center_y - padding_y,
        (float)maxWidth + padding_x * 2,
        90.0f + padding_y * 2
    };

    DrawRectangleLinesEx(menuBox, 3.0f, WHITE);
}

void Renderer::draw(const Game& game) {
    drawField(game.getField());
    drawFigure(game.getCurrentFigure());
    drawNextFigure(game.getNextFigure());
    drawInfo(game);
}

//--------------------------------------------------------------------

void Renderer::drawField(const Field& field) {
    int fieldW = field.getWidth() * scale;
    int fieldH = (field.getHeight() - hide_rows) * scale;

    DrawRectangle(mv_x, mv_y, fieldW, fieldH, Fade(BLACK, 0.7f));

    for (int i = hide_rows; i < field.getHeight(); i++) {
        for (int j = 0; j < field.getWidth(); j++) {
            int x = mv_x + j * scale;
            int y = mv_y + (i - hide_rows) * scale;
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
            int x = mv_x + (figure.getX() + j) * scale;
            int y = mv_y + (figure.getY() + i - hide_rows) * scale;
            if (shape[i][j] == 1 && figure.getY() + i >= hide_rows) {
                DrawRectangle(x, y, scale, scale, getColor(figure.getType()));
            }
        }
    }
}

void Renderer::drawNextFigure(const Figure& figure) {
    const int (*shape)[4] = figure.getShape();
    int cell = 30;
    int preview_x = 435;
    int preview_y = 200;
    DrawText("Next:", preview_x, preview_y - 40, 30, LIGHTGRAY);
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

    int pad_x = 15;
    int headerWidth = MeasureText("---Control---", 27);
    float box_x = 435.0f - pad_x;
    float box_w = (float)headerWidth + pad_x * 2;

    Rectangle controlBox = { box_x, 360.0f, box_w, 290.0f };
    DrawRectangleRec(controlBox, Fade(BLACK, 0.7f));
    DrawRectangleLinesEx(controlBox, 1.0f, DARKGRAY);

    DrawText(TextFormat("Score: %d", score), 435, 50, 30, SKYBLUE );
    DrawText(TextFormat("Level: %d", level), 435, 85, 30, PURPLE );
    DrawText(TextFormat("---Control---"), 435, 370, 27, LIGHTGRAY );
    DrawText(TextFormat("Left: A"), 435, 410, 25, WHITE );
    DrawText(TextFormat("Right: D"), 435, 440, 25, WHITE );
    DrawText(TextFormat("Down: S"), 435, 470, 25, WHITE );
    DrawText(TextFormat("Turn: W"), 435, 500, 25, WHITE );
    DrawText(TextFormat("Pause: P"), 435, 540, 25, YELLOW );
    DrawText(TextFormat("Restart: R"), 435, 570, 25, YELLOW );
    DrawText(TextFormat("Exit: Q"), 435, 610, 25, RED );

    int fieldW = game.getField().getWidth() * scale;
    int fieldH = (game.getField().getHeight() - hide_rows) * scale;
    int center_x = mv_x + fieldW / 2;
    int center_y = mv_y + fieldH / 2;
    if (game.isGameOver()) {
        DrawRectangle(mv_x, mv_y, fieldW, fieldH, Fade(BLACK, 0.6f));
        int text_1 = MeasureText("GAME OVER", 50);
        DrawText("GAME OVER", center_x - text_1 / 2, center_y - 25, 50, WHITE);
        int text_2 = MeasureText("Press R to restart", 24);
        DrawText("Press R to restart", center_x - text_2 / 2, center_y + 40, 24, WHITE);
    }else if (game.isPaused()) {
        DrawRectangle(mv_x, mv_y, fieldW, fieldH, Fade(BLACK, 0.6f));
        int text_1 = MeasureText("PAUSED", 50);
        DrawText("PAUSED", center_x - text_1 / 2, center_y - 25, 50, WHITE);
        int text_2 = MeasureText("Press P to continue", 24);
        DrawText("Press P to continue", center_x - text_2 / 2, center_y + 40, 24, WHITE);
    }
}
