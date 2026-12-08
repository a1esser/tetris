#ifndef TETRIS_FIGURE_HPP
#define TETRIS_FIGURE_HPP

class Figure {
private:
    int type_;
    int rotation_;
    int x_;
    int y_;

public:
    Figure();
    Figure(int type);
    void move(int dx, int dy);
    void turn();


    const int (*getShape() const)[4];
    int getX() const;
    int getY() const;
    int getRotation() const;
    int getType() const;
};


#endif
