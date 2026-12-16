#include <iostream>
#include <array>

int main(void) {
    std::array<unsigned int, 10> heights;
    for (unsigned int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }

    // Custom insertion sort for top 3 elements
    for (unsigned int i = 1; i < 10; ++i) {
        unsigned int key = heights[i];
        int j = i - 1;
        while (j >= 0 && heights[j] < key) {
            heights[j + 1] = heights[j];
            --j;
        }
        heights[j + 1] = key;
    }

    // Output the top 3 heights
    for (unsigned int i = 0; i < 3; ++i) {
        std::cout << heights[9 - i] << '\n';
    }
    return 0;
}
