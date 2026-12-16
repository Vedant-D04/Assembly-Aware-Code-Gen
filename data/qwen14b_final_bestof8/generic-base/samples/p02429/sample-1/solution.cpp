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

    int max_subset = 1 << k;
    for (int mask = 0; mask < max_subset; ++mask) {
        int subset_sum = 0;
        std::vector<int> subset;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset_sum |= (1 << T[j]);
                subset.push_back(T[j]);
            }
        }
        std::cout << subset_sum << ": ";
        for (size_t j = 0; j < subset.size(); ++j) {
            if (j > 0) std::cout << " ";
            std::cout << subset[j];
        }
        std::cout << "\n";
    }

    return 0;
}
