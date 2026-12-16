#include <iostream>
#include <cmath>
#include <vector>

int main() {
    std::vector<int> cubes;
    std::vector<int> tetrahedrals;

    // Precompute all possible cubic numbers up to 151200
    for (int i = 0; ; ++i) {
        int cube = i * i * i;
        if (cube > 151200) break;
        cubes.push_back(cube);
    }

    // Precompute all possible tetrahedral numbers up to 151200
    for (int i = 0; ; ++i) {
        int tetrahedral = i * (i + 1) * (i + 2) / 6;
        if (tetrahedral > 151200) break;
        tetrahedrals.push_back(tetrahedral);
    }

    int n;
    while (std::cin >> n && n != 0) {
        int result = 0;
        for (int cube : cubes) {
            for (int tetrahedral : tetrahedrals) {
                if (cube + tetrahedral <= n) {
                    result = std::max(result, cube + tetrahedral);
                } else {
                    break; // No need to check further for this cube
                }
            }
        }
        std::cout << result << '\n';
    }

    return 0;
}
