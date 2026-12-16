#include <iostream>
#include <array>
#include <algorithm>

int main(void) {
    std::array<uint32_t, 10> heights;
    for (uint32_t i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }
    // Partial sort the first 3 elements in descending order
    std::partial_sort(heights.begin(), heights.begin() + 3, heights.end(), std::greater<uint32_t>());
    for (uint32_t i = 0; i < 3; ++i) {
        std::cout << heights[i] << '\n';
    }
    return 0;
}
