#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> a(N);
    for (int &x : a) std::cin >> x;

    std::unordered_map<int, int> freq;
    for (int x : a) {
        freq[x - 1]++;
        freq[x]++;
        freq[x + 1]++;
    }

    int max_count = 0;
    for (const auto &p : freq) {
        max_count = std::max(max_count, p.second);
    }

    std::cout << max_count << std::endl;
    return 0;
}
