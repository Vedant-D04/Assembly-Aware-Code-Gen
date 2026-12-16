#include <iostream>
#include <vector>
#include <cmath>

// Function to calculate cubic numbers up to a given limit
std::vector<int> generateCubicNumbers(int limit) {
    std::vector<int> cubics;
    int n = 0;
    while (true) {
        int cubic = n * n * n;
        if (cubic > limit) break;
        cubics.push_back(cubic);
        ++n;
    }
    return cubics;
}

// Function to calculate tetrahedral numbers up to a given limit
std::vector<int> generateTetrahedralNumbers(int limit) {
    std::vector<int> tetrahedrals;
    int n = 0;
    while (true) {
        int tetrahedral = n * (n + 1) * (n + 2) / 6;
        if (tetrahedral > limit) break;
        tetrahedrals.push_back(tetrahedral);
        ++n;
    }
    return tetrahedrals;
}

int main() {
    // Generate cubic and tetrahedral numbers up to the maximum possible input (151200)
    std::vector<int> cubics = generateCubicNumbers(151200);
    std::vector<int> tetrahedrals = generateTetrahedralNumbers(151200);

    int input;
    while (std::cin >> input && input != 0) {
        int maxFuel = 0;
        // Check all combinations of cubic and tetrahedral numbers
        for (int cubic : cubics) {
            if (cubic > input) break; // No need to check further if cubic exceeds input
            for (int tetrahedral : tetrahedrals) {
                if (cubic + tetrahedral > input) break; // No need to check further if sum exceeds input
                maxFuel = std::max(maxFuel, cubic + tetrahedral);
            }
        }
        std::cout << maxFuel << std::endl;
    }
    return 0;
}
