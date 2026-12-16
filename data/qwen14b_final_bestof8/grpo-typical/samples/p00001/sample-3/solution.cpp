#include <iostream>
#include <array>
#include <algorithm>

int main(void) {
    std::array<uint, 10> heights;
    for (uint i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }

    // Find the top three largest elements
    uint first = 0, second = 0, third = 0;
    for (const auto& height : heights) {
        if (height > first) {
            third = second;
            second = first;
            first = height;
        } else if (height > second) {
            third = second;
            second = height;
        } else if (height > third) {
            third = height;
        }
    }

    // Output the top three largest elements
    std::cout << first << '\n';
    std::cout << second << '\n';
    std::cout << third << '\n';

    return 0;
}
