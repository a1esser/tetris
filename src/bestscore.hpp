#ifndef TETRIS_BESTSCORE_HPP
#define TETRIS_BESTSCORE_HPP

#include "game.hpp"
#include <string>

int loadBestScore(const std::string& path);
void saveBestScore(const std::string& path, int score);
void updateBestScore(const Game& game, int& bestScore);

#endif
