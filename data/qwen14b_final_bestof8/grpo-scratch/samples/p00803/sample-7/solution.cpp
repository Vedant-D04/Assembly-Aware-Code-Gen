#include <iostream>
#include <vector>
#include <cmath>

int main() {
    std::vector<int> cubes;
    std::vector<int> tetrahedrals;

    // Generate all possible cubic numbers up to 151200
    for (int i = 0; i * i * i <= 151200; ++i) {
        cubes.push_back(i * i * i);
    }

    // Generate all possible tetrahedral numbers up to 151200
    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= 151200; ++i) {
        tetrahedrals.push_back(i * (i + 1) * (i + 2) / 6);
    }

    int number;
    while (std::cin >> number && number > 0) {
        int max_fuel = 0;
        for (int cube : cubes) {
            if (cube > number) break;
            auto it = std::upper_bound(tetrahedrals.begin(), tetrahedrals.end(), number - cube);
            if (it != tetrahedrals.begin()) {
                int tetrahedral = *(--it);
                max_fuel = std::max(max_fuel, cube + tetrahedral);
            }
        }
        std::cout << max_fuel << std::endl;
    }

    return 0;
}
