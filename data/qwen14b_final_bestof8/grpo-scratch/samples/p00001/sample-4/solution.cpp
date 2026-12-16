#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> heights(10);
    
    // Read the heights of the mountains
    for (int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }
    
    // Sort the heights in descending order
    std::sort(heights.begin(), heights.end(), std::greater<int>());
    
    // Output the top three heights
    for (int i = 0; i < 3; ++i) {
        std::cout << heights[i] << std::endl;
    }
    
    return 0;
}
