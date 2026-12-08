#include "figure.hpp"
#include "shapes.hpp"

Figure::Figure() {
    type_ = 1;
    x_ = 3;
    y_ = 0;
    rotation_ = 0;
}

Figure::Figure(int type) {
    type_ = type;
    x_ = 3;
    y_ = 0;
    rotation_ = 0;
}

//--------------------------------------------------------------------

void Figure::move(int dx, int dy) {
    x_ += dx;
    y_ += dy;
}

void Figure::turn() {
    if (rotation_ < 3) {
        rotation_++;
    }else {
        rotation_ = 0;
    }
}


//--------------------------------------------------------------------

int Figure::getX() const {
    return x_;
}

int Figure::getY() const {
    return y_;
}

int Figure::getRotation() const {
    return rotation_;
}

int Figure::getType() const {
    return type_;
}

const int (*Figure::getShape() const)[4] {
    return shapes[type_ - 1][rotation_];
}