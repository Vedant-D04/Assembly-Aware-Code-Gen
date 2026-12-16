#include <iostream>
#include <array>
#include <algorithm>

int main() {
    std::array<uint32_t, 3> top_three = {0, 0, 0}; // Initialize with zeros

    for (uint32_t i = 0; i < 10; ++i) {
        uint32_t height;
        std::cin >> height;

        // Insert the new height into the top three if it's greater than the smallest
        if (height > top_three[2]) {
            if (height > top_three[1]) {
                if (height > top_three[0]) {
                    top_three[2] = top_three[1];
                    top_three[1] = top_three[0];
                    top_three[0] = height;
                } else {
                    top_three[2] = top_three[1];
                    top_three[1] = height;
                }
            } else {
                top_three[2] = height;
            }
        }
    }

    // Print the top three heights in descending order
    for (uint32_t i = 0; i < 3; ++i) {
        std::cout << top_three[i] << '\n';
    }

    return 0;
}
