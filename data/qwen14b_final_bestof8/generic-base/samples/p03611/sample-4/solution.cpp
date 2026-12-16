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

    std::unordered_map<int, int> freq;
    for (int x : a) {
        ++freq[x - 1];
        ++freq[x];
        ++freq[x + 1];
    }

    int max_count = 0;
    for (const auto& [key, value] : freq) {
        if (value > max_count) {
            max_count = value;
        }
    }

    std::cout << max_count << std::endl;
    return 0;
}
