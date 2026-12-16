#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> T(k);
    for (int i = 0; i < k; ++i) {
        std::cin >> T[i];
    }

    int limit = 1 << k;
    for (int mask = 0; mask < limit; ++mask) {
        int subset_sum = 0;
        std::vector<int> subset;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset_sum |= 1 << T[j];
                subset.push_back(T[j]);
            }
        }
        std::cout << subset_sum << ": ";
        std::sort(subset.begin(), subset.end());
        for (size_t i = 0; i < subset.size(); ++i) {
            std::cout << subset[i];
            if (i + 1 < subset.size()) {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }

    return 0;
}
