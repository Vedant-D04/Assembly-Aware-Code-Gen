#include <iostream>
#include <vector>
#include <cmath>

int main() {
    std::vector<int> cubes;
    std::vector<int> tetrahedrals;

    // Generate all possible cubic numbers up to 151200
    for (int i = 0; ; ++i) {
        int cube = i * i * i;
        if (cube > 151200) break;
        cubes.push_back(cube);
    }

    // Generate all possible tetrahedral numbers up to 151200
    for (int i = 0; ; ++i) {
        int tetrahedral = i * (i + 1) * (i + 2) / 6;
        if (tetrahedral > 151200) break;
        tetrahedrals.push_back(tetrahedral);
    }

    // Process each input number
    int input;
    while (std::cin >> input && input != 0) {
        int maxFuel = 0;
        for (int cube : cubes) {
            auto it = std::upper_bound(tetrahedrals.begin(), tetrahedrals.end(), input - cube);
            if (it != tetrahedrals.begin()) {
                --it;
                int currentFuel = cube + *it;
                if (currentFuel > maxFuel) {
                    maxFuel = currentFuel;
                }
            }
        }
        std::cout << maxFuel << std::endl;
    }

    return 0;
}
