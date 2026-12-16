#include <iostream>
#include <vector>
#include <cmath>

int main() {
    std::vector<int> cubics;
    std::vector<int> tetrahedrals;

    // Precompute cubic numbers up to 151200
    for (int i = 0; i * i * i <= 151200; ++i) {
        cubics.push_back(i * i * i);
    }

    // Precompute tetrahedral numbers up to 151200
    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= 151200; ++i) {
        tetrahedrals.push_back(i * (i + 1) * (i + 2) / 6);
    }

    int n;
    while (std::cin >> n && n > 0) {
        int max_sum = 0;
        for (int c : cubics) {
            if (c > n) break;
            auto it = std::upper_bound(tetrahedrals.begin(), tetrahedrals.end(), n - c);
            if (it != tetrahedrals.begin()) {
                --it;
                max_sum = std::max(max_sum, c + *it);
            }
        }
        std::cout << max_sum << '\n';
    }

    return 0;
}
