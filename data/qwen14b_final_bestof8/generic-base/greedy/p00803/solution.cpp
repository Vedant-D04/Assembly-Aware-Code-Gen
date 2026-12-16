#include <iostream>
#include <vector>
#include <cmath>

int main() {
    std::vector<int> cubes;
    std::vector<int> tetrahedrals;

    // Precompute all possible cubic numbers up to 151200
    for (int i = 0; i * i * i <= 151200; ++i) {
        cubes.push_back(i * i * i);
    }

    // Precompute all possible tetrahedral numbers up to 151200
    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= 151200; ++i) {
        tetrahedrals.push_back(i * (i + 1) * (i + 2) / 6);
    }

    int n;
    while (std::cin >> n && n > 0) {
        int max_fuel = 0;
        for (int cube : cubes) {
            if (cube > n) break;
            int remaining = n - cube;
            auto it = std::upper_bound(tetrahedrals.begin(), tetrahedrals.end(), remaining);
            if (it != tetrahedrals.begin()) {
                int tetrahedral = *(--it);
                max_fuel = std::max(max_fuel, cube + tetrahedral);
            }
        }
        std::cout << max_fuel << '\n';
    }
    return 0;
}
