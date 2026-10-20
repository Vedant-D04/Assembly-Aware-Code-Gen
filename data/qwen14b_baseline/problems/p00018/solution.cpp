#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> numbers(5);
    
    // Read the five numbers
    for (int i = 0; i < 5; ++i) {
        std::cin >> numbers[i];
    }
    
    // Sort the numbers in descending order
    std::sort(numbers.begin(), numbers.end(), std::greater<int>());
    
    // Print the sorted numbers
    for (int i = 0; i < 5; ++i) {
        std::cout << numbers[i];
        if (i < 4) {
            std::cout << " ";
        }
    }
    
    std::cout << std::endl;
    
    return 0;
}
