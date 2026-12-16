#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> heights(10);
    for (int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }
    
    std::sort(heights.begin(), heights.end(), std::greater<int>());
    
    for (int i = 0; i < 3; ++i) {
        std::cout << heights[i] << std::endl;
    }
    
    return 0;
}
