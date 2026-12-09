#include "field.hpp"
#include "figure.hpp"

Field::Field() {
    for (int i = 0; i < height_; i++) {
        for (int j = 0; j < width_; j++) {
            arr_[i][j] = 0;
        }
    }
}

//--------------------------------------------------------------------

bool Field::canPlace(const Figure &figure) const {
    const int (*shape)[4] = figure.getShape();
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (shape[i][j] == 1) {
                int field_y = figure.getY() + i;
                int field_x = figure.getX() + j;
                if (field_x < 0 || field_x >= width_ || field_y < 0 ||
                    field_y >= height_ || arr_[field_y][field_x] != 0) {
                    return false;
                }
            }
        }
    }
    return true;
}

void Field::place(const Figure &figure) {
    if (canPlace(figure)) {
        const int (*shape)[4] = figure.getShape();
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                int field_y = figure.getY() + i;
                int field_x = figure.getX() + j;
                if (shape[i][j] == 1) {
                    arr_[field_y][field_x] = figure.getType();
                }
            }
        }
    }
}

void Field::moveLines(int line_number) {
    for (int i = 0; i < line_number; i++) {
        for (int j = 0; j < width_; j++) {
            arr_[line_number - i][j] = arr_[line_number - i - 1][j];
        }
    }
    for (int j = 0; j < width_; j++) {
        arr_[0][j] = 0;
    }
}

int Field::clearLines() {
    int count_lines = 0;
    int i = height_ - 1;
    while (i >= 0) {
        int count = 0;
        for (int j = 0; j < width_; j++) {
            if (arr_[i][j] != 0) {
                count++;
            }
        }
        if (count == width_) {
            moveLines(i);
            count_lines++;
        }else {
            i--;
        }
    }
    return count_lines;
}

bool Field::isGameOver(const Figure& figure) const {
    return !canPlace(figure);
}

int Field::getWidth() const {
    return width_;
}

int Field::getHeight() const {
    return height_;
}

int Field::getCell(int row, int col) const {
    return arr_[row][col];
}