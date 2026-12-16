#include <iostream>
#include <array>
#include <algorithm>

void customPartialSort(std::array<int, 10>& heights, int n) {
    std::make_heap(heights.begin(), heights.begin() + 3, std::greater<int>());
    for (int i = 3; i < n; ++i) {
        if (heights[i] > heights[2]) {
            std::pop_heap(heights.begin(), heights.begin() + 3, std::greater<int>());
            heights[2] = heights[i];
            std::push_heap(heights.begin(), heights.begin() + 3, std::greater<int>());
        }
    }
}

int main(void) {
    std::array<int, 10> heights;
    for (int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }
    customPartialSort(heights, 10);
    std::sort(heights.begin(), heights.begin() + 3, std::greater<int>());
    for (int i = 0; i < 3; ++i) {
        std::cout << heights[i] << '\n';
    }
    return 0;
}
