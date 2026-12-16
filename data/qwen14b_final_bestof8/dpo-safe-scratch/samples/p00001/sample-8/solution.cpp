#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> heights(10);
    for (auto &height : heights) {
        std::cin >> height;
    }
    std::sort(heights.rbegin(), heights.rend());
    for (int i = 0; i < 3; ++i) {
        std::cout << heights[i] << std::endl;
    }
    return 0;
}
