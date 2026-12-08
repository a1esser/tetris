#include "game.hpp"
#include <random>

int randData() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 7);

    return dist(gen);
}

//--------------------------------------------------------------------

Game::Game() {
    score_ = 0;
    level_ = 0;
    currentFigure_ = Figure(randData());
    nextFigure_ = Figure(randData());
    gameOver_ = false;
    paused_ = false;
}

//--------------------------------------------------------------------

void Game::spawnFigure() {
    currentFigure_ = nextFigure_;
    nextFigure_ = Figure(randData());
    if (!field_.canPlace(currentFigure_)) {
        gameOver_ = true;
    }
}

void Game::update() {
    if (!isPaused()) {
        currentFigure_.move(0, 1);
        if (!field_.canPlace(currentFigure_)) {
            currentFigure_.move(0, -1);
            field_.place(currentFigure_);
            int num = field_.clearLines();
            calculateScore(num);
            spawnFigure();
        }
    }
}

void Game::calculateScore(int num) {
    if (num == 0) {
        score_ += 0;
    }else if (num == 1) {
        score_ += 100;
    }else if (num == 2) {
        score_ += 200;
    }else if (num == 3) {
        score_ += 300;
    }else if (num == 4) {
        score_ += 400;
    }

    while (score_ >= 1000) {
        score_ -= 1000;
        level_ ++;
    }
}

void Game::restart() {
    score_ = 0;
    level_ = 0;
    currentFigure_ = Figure(randData());
    nextFigure_ = Figure(randData());
    field_ = Field();
    gameOver_ = false;
}

void Game::pause() {
    paused_ = !paused_;
}

bool Game::isPaused() const {
    return paused_;
}

bool Game::isGameOver() const {
    return gameOver_;
}

void Game::start() {
    while (!isGameOver()) {
        update();
    }
}

void Game::moveLeft() {
    if (isPaused()) {
        return;
    }
    currentFigure_.move(-1, 0);
    if (!field_.canPlace(currentFigure_)) {
        currentFigure_.move(1, 0);
    }
}

void Game::moveRight() {
    if (isPaused()) {
        return;
    }
    currentFigure_.move(1, 0);
    if (!field_.canPlace(currentFigure_)) {
        currentFigure_.move(-1, 0);
    }
}

void Game::rotateFigure() {
    if (isPaused()) {
        return;
    }
    currentFigure_.turn();
    if (!field_.canPlace(currentFigure_)) {
        for (int i = 0; i < 3; i++) {
            currentFigure_.turn();
        }
    }
}

const Field& Game::getField() const {
    return field_;
}

const Figure& Game::getCurrentFigure() const {
    return currentFigure_;
}

int Game::getScore() const {
    return score_;
}

int Game::getLevel() const {
    return level_;
}