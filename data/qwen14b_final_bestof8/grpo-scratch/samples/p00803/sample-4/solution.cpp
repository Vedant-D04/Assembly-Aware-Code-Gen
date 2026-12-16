#include <iostream>
#include <vector>
#include <cmath>

int main() {
    std::vector<int> cubes;
    std::vector<int> tetrahedrals;

    // Precompute all possible cubic numbers up to 151200
    for (int n = 0; n * n * n <= 151200; ++n) {
        cubes.push_back(n * n * n);
    }

    // Precompute all possible tetrahedral numbers up to 151200
    for (int n = 0; n * (n + 1) * (n + 2) / 6 <= 151200; ++n) {
        tetrahedrals.push_back(n * (n + 1) * (n + 2) / 6);
    }

    int input;
    while (std::cin >> input && input != 0) {
        int maxFuel = 0;
        for (int cube : cubes) {
            if (cube > input) break;
            int remaining = input - cube;
            auto it = std::upper_bound(tetrahedrals.begin(), tetrahedrals.end(), remaining);
            if (it != tetrahedrals.begin()) {
                int tetrahedral = *(--it);
                maxFuel = std::max(maxFuel, cube + tetrahedral);
            }
        }
        std::cout << maxFuel << std::endl;
    }

    return 0;
}
