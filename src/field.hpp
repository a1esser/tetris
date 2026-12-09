#ifndef TETRIS_FIELD_HPP
#define TETRIS_FIELD_HPP

#include "figure.hpp"

class Field {
public:
    Field();

    bool canPlace(const Figure &figure) const;
    void place(const Figure &figure);
    void moveLines(int line_number);
    int clearLines();
    bool isGameOver(const Figure& figure) const;

    int getWidth() const;
    int getHeight() const;
    int getCell(int row, int col) const;

private:
    int height_ = 22;
    int width_ = 10;
    int arr_[22][10];
};

#endif
