#include <iostream>
#include <array>

int main(void) {
    std::array<uint32_t, 10> heights;
    for (uint32_t i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }

    // Find the top 3 elements using a min-heap approach
    std::array<uint32_t, 3> top3 = {0, 0, 0};
    for (uint32_t i = 0; i < 10; ++i) {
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

    // Output the top 3 elements in descending order
    for (uint32_t i = 0; i < 3; ++i) {
        std::cout << top3[i] << '\n';
    }
    return 0;
}
