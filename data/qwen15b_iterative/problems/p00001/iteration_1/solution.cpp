#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> heights(10);
    
    // Read the heights of the mountains
    for (int i = 0; i < 10; ++i) {
        std::cin >> heights[i];
    }
    
    // Sort the heights in descending order using a custom comparator
    std::sort(heights.begin(), heights.end(), [](int a, int b) { return a > b; });
    
    // Print the top three mountains
    std::cout << heights[0] << std::endl;
    std::cout << heights[1] << std::endl;
    std::cout << heights[2] << std::endl;
    
    return 0;
}
