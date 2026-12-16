#include <iostream>
#include <algorithm>

int main() {
    int heights[10];
    for (int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }
    
    std::sort(heights, heights + 10, std::greater<int>());
    
    for (int i = 0; i < 3; ++i) {
        std::cout << heights[i] << '\n';
    }
    
    return 0;
}
