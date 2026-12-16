#include <iostream>

int main() {
    int heights[10];
    for (int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }

    int first = 0, second = 0, third = 0;

    for (int i = 0; i < 10; ++i) {
        if (heights[i] > first) {
            third = second;
            second = first;
            first = heights[i];
        } else if (heights[i] > second) {
            third = second;
            second = heights[i];
        } else if (heights[i] > third) {
            third = heights[i];
        }
    }

    std::cout << first << '\n' << second << '\n' << third << '\n';

    return 0;
}
