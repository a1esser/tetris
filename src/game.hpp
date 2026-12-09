#ifndef TETRIS_GAME_HPP
#define TETRIS_GAME_HPP

#include "figure.hpp"
#include "field.hpp"

class Game {
public:
    Game();

    void start();
    void spawnFigure();
    void update();
    void calculateScore(int num);
    void restart();

    void moveLeft();
    void moveRight();
    void rotateFigure();
    void pause();

    bool isPaused() const;
    bool isGameOver() const;

    const Field& getField() const;
    const Figure& getCurrentFigure() const;
    const Figure& getNextFigure() const;

    int getScore() const;
    int getLevel() const;

    double getFallInterval() const;

    void softDrop();
    void hardDrop();

private:
    Field field_;
    Figure currentFigure_;
    Figure nextFigure_;

    int score_;
    int level_;
    int lines_;

    bool gameOver_;
    bool paused_;
};

#endif
