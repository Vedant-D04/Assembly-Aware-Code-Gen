#include <iostream>

int main() {
    int heights[10];
    for (int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }

    int top3[3] = {0, 0, 0};
    for (int i = 0; i < 10; ++i) {
        if (heights[i] > top3[0]) {
            top3[2] = top3[1];
            top3[1] = top3[0];
            top3[0] = heights[i];
        } else if (heights[i] > top3[1]) {
            top3[2] = top3[1];
            top3[1] = heights[i];
        } else if (heights[i] > top3[2]) {
            top3[2] = heights[i];
        }
    }

    for (int i = 0; i < 3; ++i) {
        std::cout << top3[i] << '\n';
    }
    return 0;
}
