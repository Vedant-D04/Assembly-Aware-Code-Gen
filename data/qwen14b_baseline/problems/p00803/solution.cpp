#include <iostream>
#include <vector>
#include <cmath>

// Function to generate all cubic numbers up to max_value
std::vector<int> generateCubicNumbers(int max_value) {
    std::vector<int> cubics;
    int n = 0;
    while (true) {
        int cubic = n * n * n;
        if (cubic > max_value) break;
        cubics.push_back(cubic);
        ++n;
    }
    return cubics;
}

// Function to generate all tetrahedral numbers up to max_value
std::vector<int> generateTetrahedralNumbers(int max_value) {
    std::vector<int> tetrahedrals;
    int n = 0;
    while (true) {
        int tetrahedral = n * (n + 1) * (n + 2) / 6;
        if (tetrahedral > max_value) break;
        tetrahedrals.push_back(tetrahedral);
        ++n;
    }
    return tetrahedrals;
}

int main() {
    int max_value = 151200;
    std::vector<int> cubics = generateCubicNumbers(max_value);
    std::vector<int> tetrahedrals = generateTetrahedralNumbers(max_value);

    int input;
    while (std::cin >> input && input != 0) {
        int result = 0;
        for (int cubic : cubics) {
            for (int tetrahedral : tetrahedrals) {
                if (cubic + tetrahedral <= input) {
                    result = std::max(result, cubic + tetrahedral);
                } else {
                    break; // No need to check further if tetrahedral exceeds the remaining value
                }
            }
        }
        std::cout << result << std::endl;
    }

    return 0;
}
