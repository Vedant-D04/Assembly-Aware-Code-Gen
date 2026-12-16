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
    std::sort(heights.rbegin(), heights.rend());
    
    // Print the top three mountains
    for (int i = 0; i < 3; ++i) {
        std::cout << heights[i] << std::endl;
    }
    
    return 0;
}
