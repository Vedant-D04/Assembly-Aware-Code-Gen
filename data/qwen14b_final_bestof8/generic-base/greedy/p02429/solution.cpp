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
        int subset_sum = 0;
        std::vector<int> subset_elements;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset_sum |= (1 << T[j]);
                subset_elements.push_back(T[j]);
            }
        }
        std::cout << subset_sum << ": ";
        std::sort(subset_elements.begin(), subset_elements.end());
        for (size_t j = 0; j < subset_elements.size(); ++j) {
            std::cout << subset_elements[j];
            if (j + 1 < subset_elements.size()) {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }

    return 0;
}
