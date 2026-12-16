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

    // Calculate the frequency of each number after possible adjustments
    for (int i = 0; i < N; ++i) {
        frequency[a[i]]++;
        if (a[i] > 0) {
            frequency[a[i] - 1]++;
        }
        if (a[i] < 99999) {
            frequency[a[i] + 1]++;
        }
    }

    // Find the maximum frequency
    int max_count = 0;
    for (const auto& pair : frequency) {
        max_count = std::max(max_count, pair.second);
    }

    std::cout << max_count << std::endl;

    return 0;
}
