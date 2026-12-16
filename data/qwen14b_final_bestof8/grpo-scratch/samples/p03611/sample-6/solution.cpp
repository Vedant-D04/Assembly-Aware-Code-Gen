#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> a(N);
    for (int &x : a) {
        std::cin >> x;
    }

    std::unordered_map<int, int> frequency;

    // Calculate the frequency of each number
    for (const int &x : a) {
        frequency[x]++;
    }

    // Calculate the frequency of each possible value after adding/subtracting 1
    std::unordered_map<int, int> modified_frequency;
    for (const auto &pair : frequency) {
        int value = pair.first;
        int count = pair.second;
        modified_frequency[value - 1] += count;
        modified_frequency[value] += count;
        modified_frequency[value + 1] += count;
    }

    // Find the maximum frequency
    int max_count = 0;
    for (const auto &pair : modified_frequency) {
        max_count = std::max(max_count, pair.second);
    }

    std::cout << max_count << std::endl;

    return 0;
}
