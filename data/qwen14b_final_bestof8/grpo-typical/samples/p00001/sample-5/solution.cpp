#include <iostream>
#include <array>
#include <algorithm>

int main(void) {
    std::array<uint32_t, 10> heights;
    for (size_t i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }
    
    // Partial sort to get the top 3 elements
    std::partial_sort(heights.begin(), heights.begin() + 3, heights.end(), std::greater<uint32_t>());
    
    for (size_t i = 0; i < 3; ++i) {
        std::cout << heights[i] << '\n';
    }
    
    return 0;
}
