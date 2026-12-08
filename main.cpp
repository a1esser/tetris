#include <iostream>
#include "figure.hpp"

const int width = 10;
const int height = 22;

int main() {
    int arr[height][width];

    Figure T(1);
    T.turn();

    const int (*shape)[4] = T.getShape();
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            std::cout << shape[i][j] << " ";
        }
        std::cout << "\n";
    }

}