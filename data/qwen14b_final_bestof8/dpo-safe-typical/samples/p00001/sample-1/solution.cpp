#include <iostream>
#include <array>

int main(void) {
    std::array<unsigned int, 10> heights;
    for (unsigned int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }

    // Initialize the top three elements
    unsigned int top1 = 0, top2 = 0, top3 = 0;
    
    for (unsigned int i = 0; i < 10; ++i) {
        if (heights[i] > top1) {
            top3 = top2;
            top2 = top1;
            top1 = heights[i];
        } else if (heights[i] > top2) {
            top3 = top2;
            top2 = heights[i];
        } else if (heights[i] > top3) {
            top3 = heights[i];
        }
    }

    std::cout << top1 << '\n';
    std::cout << top2 << '\n';
    std::cout << top3 << '\n';

    return 0;
}
