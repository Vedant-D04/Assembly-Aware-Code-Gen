#include <iostream>
#include <array>

int main() {
    std::array<unsigned int, 10> heights;
    for (unsigned int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }

    // Custom selection sort to find the top 3 elements
    for (unsigned int i = 0; i < 3; ++i) {
        unsigned int max_idx = i;
        for (unsigned int j = i + 1; j < 10; ++j) {
            if (heights[j] > heights[max_idx]) {
                max_idx = j;
            }
        }
        // Swap the found maximum element with the i-th element
        unsigned int temp = heights[i];
        heights[i] = heights[max_idx];
        heights[max_idx] = temp;
    }

    // Print the top 3 elements
    for (unsigned int i = 0; i < 3; ++i) {
        std::cout << heights[i] << '\n';
    }
    return 0;
}
