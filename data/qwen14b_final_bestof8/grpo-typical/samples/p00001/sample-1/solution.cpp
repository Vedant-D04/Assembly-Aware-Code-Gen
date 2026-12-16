#include <iostream>
#include <array>
#include <algorithm>

int main() {
    std::array<unsigned int, 10> heights;
    for (unsigned int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }

    // Custom selection sort to find the top 3 elements
    for (unsigned int i = 0; i < 3; ++i) {
        unsigned int max_index = i;
        for (unsigned int j = i + 1; j < 10; ++j) {
            if (heights[j] > heights[max_index]) {
                max_index = j;
            }
        }
        // Swap the found maximum element with the current position
        std::swap(heights[i], heights[max_index]);
    }

    for (unsigned int i = 0; i < 3; ++i) {
        std::cout << heights[i] << '\n';
    }
    return 0;
}
