#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
    }

    std::unordered_map<int, int> frequency;

    // Calculate the frequency of each element
    for (int num : a) {
        frequency[num]++;
    }

    // Calculate the frequency of each possible value after incrementing or decrementing
    std::unordered_map<int, int> new_frequency;
    for (const auto& [num, count] : frequency) {
        if (num > 0) {
            new_frequency[num - 1] += count;
        }
        new_frequency[num] += count;
        if (num < 99999) {
            new_frequency[num + 1] += count;
        }
    }

    // Find the maximum frequency
    int max_count = 0;
    for (const auto& [num, count] : new_frequency) {
        if (count > max_count) {
            max_count = count;
        }
    }

    std::cout << max_count << std::endl;
    return 0;
}
