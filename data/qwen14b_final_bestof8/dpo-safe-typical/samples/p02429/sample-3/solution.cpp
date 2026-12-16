#include <iostream>
#include <vector>
#include <bitset>

int main() {
    int n, k;
    std::vector<int> b;

    std::cin >> n;
    std::cin >> k;
    b.resize(k);
    for (int i = 0; i < k; ++i) {
        std::cin >> b[i];
    }

    int total_subsets = 1 << k;
    for (int mask = 0; mask < total_subsets; ++mask) {
        int subset_sum = 0;
        std::vector<int> subset_elements;

        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset_sum += (1 << b[j]);
                subset_elements.push_back(b[j]);
            }
        }

        std::cout << subset_sum << ": ";
        for (size_t j = 0; j < subset_elements.size(); ++j) {
            std::cout << subset_elements[j];
            if (j + 1 < subset_elements.size()) {
                std::cout << " ";
            }
        }
        std::cout << std::endl;
    }

    return 0;
}
