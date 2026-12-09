#include "game.hpp"
#include <random>
#include <cmath>
#include <algorithm>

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
    lines_ = 0;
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
    if (!isPaused() && !isGameOver()) {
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
        return;
    }
    static const int points[5] = {0, 100, 300, 500, 800};
    num = std::min(num, 4);
    score_ += points[num] * (level_ + 1);
    lines_ += num;
    level_ = lines_ / 10;
}

void Game::restart() {
    score_ = 0;
    level_ = 0;
    lines_ = 0;
    currentFigure_ = Figure(randData());
    nextFigure_ = Figure(randData());
    field_ = Field();
    gameOver_ = false;
    paused_ = false;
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

// void Game::start() {
//     while (!isGameOver()) {
//         update();
//     }
// }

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

const Figure& Game::getNextFigure() const {
    return nextFigure_;
}

int Game::getScore() const {
    return score_;
}

int Game::getLevel() const {
    return level_;
}

double Game::getFallInterval() const {
    double interval = 0.8 * std::pow(0.85, level_);
    interval = std::max(interval, 0.08);
    return interval;
}

void Game::softDrop() {
    if (isPaused() || isGameOver()) return;
    currentFigure_.move(0, 1);
    if (field_.canPlace(currentFigure_)) {
        score_ += 1;
    } else {
        currentFigure_.move(0, -1);
    }
}

void Game::hardDrop() {
    while (true) {
        currentFigure_.move(0, 1);
        if (field_.canPlace(currentFigure_)) {
            score_ += 2;
        } else {
            currentFigure_.move(0, -1);
            break;
        }
    }
    field_.place(currentFigure_);
    int num = field_.clearLines();
    calculateScore(num);
    spawnFigure();
}
