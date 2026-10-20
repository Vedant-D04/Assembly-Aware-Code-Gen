#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
        --a[i]; // Convert to 0-based index
    }

    std::unordered_map<int, int> like_count;
    for (int i = 0; i < N; ++i) {
        like_count[a[i]]++;
    }

    int friendly_pairs = 0;
    for (const auto& [rabbit, count] : like_count) {
        if (count > 0 && like_count.find(i) != like_count.end()) {
            friendly_pairs += count * like_count[i];
        }
    }

    std::cout << friendly_pairs / 2 << std::endl; // Each pair is counted twice
    return 0;
}
