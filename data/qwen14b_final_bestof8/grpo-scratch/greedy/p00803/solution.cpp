#include <iostream>
#include <vector>
#include <cmath>

// Function to generate all cubic numbers up to maxVal
std::vector<int> generateCubicNumbers(int maxVal) {
    std::vector<int> cubics;
    int n = 0;
    while (true) {
        int cubic = n * n * n;
        if (cubic > maxVal) break;
        cubics.push_back(cubic);
        ++n;
    }
    return cubics;
}

// Function to generate all tetrahedral numbers up to maxVal
std::vector<int> generateTetrahedralNumbers(int maxVal) {
    std::vector<int> tetrahedrals;
    int n = 0;
    while (true) {
        int tetrahedral = n * (n + 1) * (n + 2) / 6;
        if (tetrahedral > maxVal) break;
        tetrahedrals.push_back(tetrahedral);
        ++n;
    }
    return tetrahedrals;
}

int main() {
    // Generate cubic and tetrahedral numbers up to 151200
    const int maxVal = 151200;
    std::vector<int> cubics = generateCubicNumbers(maxVal);
    std::vector<int> tetrahedrals = generateTetrahedralNumbers(maxVal);

    // Process each input number
    int input;
    while (std::cin >> input && input != 0) {
        int maxSum = 0;
        for (int cubic : cubics) {
            if (cubic > input) break;
            for (int tetrahedral : tetrahedrals) {
                if (cubic + tetrahedral > input) break;
                maxSum = std::max(maxSum, cubic + tetrahedral);
            }
        }
        std::cout << maxSum << std::endl;
    }

    return 0;
}
