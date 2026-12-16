#include <iostream>
#include <vector>
#include <cmath>

// Function to generate all cubic numbers up to a given limit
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

// Function to generate all tetrahedral numbers up to a given limit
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

// Function to find the maximum sum of a cubic and a tetrahedral number <= target
int maxSumOfCubicAndTetrahedral(int target, const std::vector<int>& cubics, const std::vector<int>& tetrahedrals) {
    int maxSum = 0;
    for (int cubic : cubics) {
        for (int tetrahedral : tetrahedrals) {
            int sum = cubic + tetrahedral;
            if (sum > target) break;
            maxSum = std::max(maxSum, sum);
        }
    }
    return maxSum;
}

int main() {
    int limit = 151200;
    std::vector<int> cubics = generateCubicNumbers(limit);
    std::vector<int> tetrahedrals = generateTetrahedralNumbers(limit);

    int input;
    while (std::cin >> input && input != 0) {
        int result = maxSumOfCubicAndTetrahedral(input, cubics, tetrahedrals);
        std::cout << result << std::endl;
    }

    return 0;
}
