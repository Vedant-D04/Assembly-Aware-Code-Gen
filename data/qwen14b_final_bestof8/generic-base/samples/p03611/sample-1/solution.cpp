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
    for (int x : a) ++freq[x];

    int max_count = 0;
    for (const auto &p : freq) {
        int x = p.first;
        int count = p.second;
        if (freq.count(x + 1)) count += freq[x + 1];
        if (freq.count(x - 1)) count += freq[x - 1];
        max_count = std::max(max_count, count);
    }

    std::cout << max_count << std::endl;
    return 0;
}
