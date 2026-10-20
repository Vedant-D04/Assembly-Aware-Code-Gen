#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

int main() {
    std::unordered_map<int, int> frequency;
    std::vector<int> numbers;
    int num;

    // Read input numbers
    while (std::cin >> num) {
        numbers.push_back(num);
        frequency[num]++;
    }

    // Find the maximum frequency
    int maxFreq = 0;
    for (const auto& pair : frequency) {
        if (pair.second > maxFreq) {
            maxFreq = pair.second;
        }
    }

    // Collect all numbers with the maximum frequency
    std::vector<int> modes;
    for (const auto& pair : frequency) {
        if (pair.second == maxFreq) {
            modes.push_back(pair.first);
        }
    }

    // Sort the modes in ascending order
    std::sort(modes.begin(), modes.end());

    // Print the modes
    for (int mode : modes) {
        std::cout << mode << std::endl;
    }

    return 0;
}
