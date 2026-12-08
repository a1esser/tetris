#ifndef TETRIS_FIELD_HPP
#define TETRIS_FIELD_HPP
#include "figure.hpp"


class Field {
private:
    int height_ = 22;
    int width_ = 10;
    int arr_[22][10];


public:
    Field();

    bool canPlace(const Figure &figure) const;
    void place(const Figure &figure);
    void moveLines(int line_number);
    void clearLines();
    bool isGameOver(const Figure& figure) const;
};


#endif
