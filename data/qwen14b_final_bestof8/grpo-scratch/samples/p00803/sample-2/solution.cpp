#include <iostream>
#include <vector>

int main() {
    std::vector<int> cubes;
    std::vector<int> tetrahedrals;

    // Generate all cubic numbers up to 151200
    for (int i = 0; i * i * i <= 151200; ++i) {
        cubes.push_back(i * i * i);
    }

    // Generate all tetrahedral numbers up to 151200
    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= 151200; ++i) {
        tetrahedrals.push_back(i * (i + 1) * (i + 2) / 6);
    }

    int input;
    while (std::cin >> input && input != 0) {
        int result = 0;
        for (int cube : cubes) {
            if (cube > input) break;
            for (int tetrahedral : tetrahedrals) {
                if (cube + tetrahedral > input) break;
                result = std::max(result, cube + tetrahedral);
            }
        }
        std::cout << result << std::endl;
    }

    return 0;
}
