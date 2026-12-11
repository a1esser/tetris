#include "renderer.hpp"
#include <string>

const int hide_rows = 2;
const int scale = 35;
const int mv_x = 50;
const int mv_y = 50;
static const Color colors[7] = { PURPLE, GREEN, RED, BLUE, ORANGE, SKYBLUE, YELLOW };

Color getColor(int type) {
    return colors[type - 1];
}

void Renderer::drawLobby(const Game& game, int currentRecord) {
    int center_y = game.getField().getHeight() * scale / 2;

    int maxWidth = MeasureText("Enter - Play", 40);
    int padding_x = 30;
    int padding_y = 20;

    Rectangle menuBox = {
        (670 - maxWidth) / 2.0f - padding_x,
        (float)center_y - padding_y,
        (float)maxWidth + padding_x * 2,
        90.0f + padding_y * 2
    };
    DrawRectangleRec(menuBox, Fade(BLACK, 0.7f));
    DrawRectangleLinesEx(menuBox, 3.0f, WHITE);

    const char* letters[] = {"T", "E", "T", "R", "I", "S"};
    Color colors[] = {RED, ORANGE, YELLOW, GREEN, SKYBLUE, PURPLE};

    int totalWidth = MeasureText("TETRIS", 80);
    int current_x = (670 - totalWidth) / 2;

    for (int i = 0; i < 6; i++) {
        DrawText(letters[i], current_x, center_y - 100, 80, colors[i]);
        current_x += MeasureText(letters[i], 80) + 80 / 10;
    }

    DrawText("Play - Enter", (670 - MeasureText("Play - Enter", 40)) / 2, center_y, 40, GREEN);
    DrawText("Exit - Q", (670 - MeasureText("Exit - Q", 40)) / 2, center_y + 50, 40, RED);
    if (currentRecord == 0) {
        DrawText("Record: 0", (670 - MeasureText("Record: 0", 30)) / 2, center_y + 125, 30, GOLD);
    } else {
        DrawText(TextFormat("Record: %d", currentRecord), (670 - MeasureText(TextFormat("Record: %d", currentRecord), 30)) / 2, center_y + 125, 30, GOLD);
    }
}

void Renderer::draw(const Game& game, int currentRecord, int newRecord) {
    drawField(game.getField());
    drawFallFigure(game.getCurrentFigure(), game.getField());
    drawFigure(game.getCurrentFigure());
    drawNextFigure(game.getNextFigure());
    drawInfo(game, currentRecord, newRecord);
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

void Renderer::drawInfo(const Game& game, int currentRecord, int newRecord) {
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

    if (currentRecord == 0) {
        DrawText("Record: 0", 435, 670, 30, GOLD );
    } else {
        DrawText(TextFormat("Record: \n%d", currentRecord), 435, 670, 30, GOLD );
    }

    int fieldW = game.getField().getWidth() * scale;
    int fieldH = (game.getField().getHeight() - hide_rows) * scale;
    int center_x = mv_x + fieldW / 2;
    int center_y = mv_y + fieldH / 2;
    if (game.isGameOver()) {
        DrawRectangle(mv_x, mv_y, fieldW, fieldH, Fade(BLACK, 0.6f));
        if (newRecord > currentRecord) {
            const char* line1 = "GAME OVER";
            const char* line2 = TextFormat("NEW RECORD! - %d", newRecord);
            const char* line3 = "Press R to restart";

            int text1 = MeasureText(line1, 50);
            int text2 = MeasureText(line2, 30);
            int text3 = MeasureText(line3, 24);

            DrawText(line1, center_x - text1 / 2, center_y - 60, 50, WHITE);
            DrawText(line2, center_x - text2 / 2, center_y - 7, 30, GOLD);
            DrawText(line3, center_x - text3 / 2, center_y + 30, 24, WHITE);
        } else {
            const char* line1 = "GAME OVER";
            const char* line2 = TextFormat("Press R to restart");

            int text1 = MeasureText(line1, 50);
            int text2 = MeasureText(line2, 24);

            DrawText(line1, center_x - text1 / 2, center_y - 30, 50, WHITE);
            DrawText(line2, center_x - text2 / 2, center_y + 35, 24, WHITE);
        }
    }else if (game.isPaused()) {
        DrawRectangle(mv_x, mv_y, fieldW, fieldH, Fade(BLACK, 0.6f));
        int text_1 = MeasureText("PAUSED", 50);
        DrawText("PAUSED", center_x - text_1 / 2, center_y - 25, 50, WHITE);
        int text_2 = MeasureText("Press P to continue", 24);
        DrawText("Press P to continue", center_x - text_2 / 2, center_y + 40, 24, WHITE);
    }
}

void Renderer::drawFallFigure(const Figure& figure, const Field& field) {
    Figure ghost = figure;
    while (true) {
        ghost.move(0, 1);
        if (!field.canPlace(ghost)) {
            ghost.move(0, -1);
            break;
        }
    }

    const int (*shape)[4] = figure.getShape();
    for (int i = 0; i < 4; i ++) {
        for (int j = 0; j < 4; j ++) {
            if (shape[i][j] == 1 && ghost.getY() + i >= hide_rows ) {
                int x = mv_x + (ghost.getX() + j) * scale;
                int y = mv_y + (ghost.getY() + i - hide_rows) * scale;
                DrawRectangle(x, y, scale, scale, Fade(getColor(ghost.getType()), 0.25f));
            }
        }
    }
}