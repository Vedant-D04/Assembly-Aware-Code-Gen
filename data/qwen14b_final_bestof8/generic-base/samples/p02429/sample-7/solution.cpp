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
    
    int total_subsets = 1 << k;
    for (int mask = 0; mask < total_subsets; ++mask) {
        std::vector<int> subset;
        int subset_value = 0;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset.push_back(T[j]);
                subset_value |= 1 << T[j];
            }
        }
        std::cout << subset_value << ": ";
        std::sort(subset.begin(), subset.end());
        for (size_t i = 0; i < subset.size(); ++i) {
            if (i > 0) std::cout << ' ';
            std::cout << subset[i];
        }
        std::cout << '\n';
    }
    
    return 0;
}
