#include <iostream>
#include <array>
#include <limits>

int main(void) {
    std::array<unsigned int, 10> heights;
    // Read heights
    for (unsigned int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }

    // Array to store top 3 heights
    std::array<unsigned int, 3> top_three = {0, 0, 0};

    // Iterate through all heights
    for (unsigned int height : heights) {
        if (height > top_three[0]) {
            top_three[2] = top_three[1];
            top_three[1] = top_three[0];
            top_three[0] = height;
        } else if (height > top_three[1]) {
            top_three[2] = top_three[1];
            top_three[1] = height;
        } else if (height > top_three[2]) {
            top_three[2] = height;
        }
    }

    // Print top 3 heights
    for (unsigned int i = 0; i < 3; ++i) {
        std::cout << top_three[i] << '\n';
    }
    return 0;
}
