#include "bestscore.hpp"
#include "game.hpp"

#include <string>
#include <fstream>

int loadBestScore(const std::string& path) {
    std::ifstream input(path);
    int score = 0;
    if (!input || !(input >> score)) {
        return 0;
    }
    return score;
}

void saveBestScore(const std::string& path, int score) {
    std::ofstream output(path);
    if (output) {
        output << score;
    }
}

void updateBestScore(const Game& game, int& bestScore) {
    if (game.getScore() > bestScore) {
        bestScore = game.getScore();
        saveBestScore("../src/best.txt", bestScore);
    }
}