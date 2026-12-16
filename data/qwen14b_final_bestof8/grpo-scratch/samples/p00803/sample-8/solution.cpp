#include <iostream>
#include <vector>
#include <cmath>

// Function to generate all cubic numbers up to maxVal
std::vector<int> generateCubicNumbers(int maxVal) {
    std::vector<int> cubicNumbers;
    for (int i = 0; ; ++i) {
        int cube = i * i * i;
        if (cube > maxVal) break;
        cubicNumbers.push_back(cube);
    }
    return cubicNumbers;
}

// Function to generate all tetrahedral numbers up to maxVal
std::vector<int> generateTetrahedralNumbers(int maxVal) {
    std::vector<int> tetrahedralNumbers;
    for (int i = 0; ; ++i) {
        int tetrahedral = i * (i + 1) * (i + 2) / 6;
        if (tetrahedral > maxVal) break;
        tetrahedralNumbers.push_back(tetrahedral);
    }
    return tetrahedralNumbers;
}

// Function to find the maximum sum of a cubic and a tetrahedral number <= target
int findMaxSum(int target, const std::vector<int>& cubics, const std::vector<int>& tets) {
    int maxSum = 0;
    for (int cubic : cubics) {
        if (cubic > target) break;
        for (int tet : tets) {
            if (cubic + tet > target) break;
            maxSum = std::max(maxSum, cubic + tet);
        }
    }
    return maxSum;
}

int main() {
    int maxVal = 151200;
    std::vector<int> cubics = generateCubicNumbers(maxVal);
    std::vector<int> tets = generateTetrahedralNumbers(maxVal);

    int input;
    while (std::cin >> input) {
        if (input == 0) break;
        std::cout << findMaxSum(input, cubics, tets) << std::endl;
    }

    return 0;
}
