#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> a(N);
    for(int i = 0; i < N; ++i) {
        std::cin >> a[i];
    }

    std::unordered_map<int, int> freq;

    // Calculate frequency of each element
    for(int x : a) {
        freq[x]++;
    }

    // Calculate frequency of each possible value after adding/subtracting 1
    std::unordered_map<int, int> new_freq;
    for(const auto& [x, count] : freq) {
        new_freq[x + 1] += count;
        new_freq[x - 1] += count;
        new_freq[x] += count;
    }

    // Find the maximum frequency
    int max_count = 0;
    for(const auto& [x, count] : new_freq) {
        max_count = std::max(max_count, count);
    }

    std::cout << max_count << std::endl;

    return 0;
}
