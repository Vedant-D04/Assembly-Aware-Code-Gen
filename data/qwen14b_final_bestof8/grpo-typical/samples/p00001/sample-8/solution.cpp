#include <iostream>
#include <array>

int main() {
    std::array<unsigned int, 10> heights;
    for (unsigned int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }

    // Insertion sort for the first 3 elements
    for (unsigned int i = 1; i < 3; ++i) {
        unsigned int key = heights[i];
        unsigned int j = i - 1;
        while (j >= 0 && heights[j] < key) {
            heights[j + 1] = heights[j];
            --j;
        }
        heights[j + 1] = key;
    }

    // Bubble sort for the remaining elements to find the top 3
    for (unsigned int i = 3; i < 10; ++i) {
        for (unsigned int j = 0; j < 3; ++j) {
            if (heights[i] > heights[j]) {
                unsigned int temp = heights[i];
                heights[i] = heights[j];
                heights[j] = temp;
            }
        }
    }

    for (unsigned int i = 0; i < 3; ++i) {
        std::cout << heights[i] << '\n';
    }
    return 0;
}
