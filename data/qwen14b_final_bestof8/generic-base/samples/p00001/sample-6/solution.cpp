#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> heights(10);
    for (auto& h : heights) std::cin >> h;
    
    std::sort(heights.begin(), heights.end(), std::greater<int>());
    
    for (int i = 0; i < 3; ++i) {
        std::cout << heights[i] << '\n';
    }
    
    return 0;
}
