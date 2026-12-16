#include <iostream>
#include <array>

int main(void) {
    std::array<unsigned int, 10> heights;
    for (unsigned int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }

    // Selection sort to find the top 3 elements
    for (unsigned int i = 0; i < 3; ++i) {
        unsigned int max_index = i;
        for (unsigned int j = i + 1; j < 10; ++j) {
            if (heights[j] > heights[max_index]) {
                max_index = j;
            }
        }
        // Swap the found maximum element with the first element
        unsigned int temp = heights[i];
        heights[i] = heights[max_index];
        heights[max_index] = temp;
    }

    for (unsigned int i = 0; i < 3; ++i) {
        std::cout << heights[i] << '\n';
    }
    return 0;
}
