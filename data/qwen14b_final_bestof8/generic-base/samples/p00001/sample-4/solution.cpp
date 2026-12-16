#include <iostream>
#include <algorithm>
#include <array>

int main() {
    std::array<int, 10> heights;
    for (int& h : heights) {
        std::cin >> h;
    }
    
    std::sort(heights.begin(), heights.end(), std::greater<int>());
    
    for (int i = 0; i < 3; ++i) {
        std::cout << heights[i] << '\n';
    }
    
    return 0;
}
