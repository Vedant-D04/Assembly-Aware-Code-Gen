#include <iostream>
#include <vector>
#include <cmath>

// Function to generate all cubic numbers up to maxVal
std::vector<int> generateCubicNumbers(int maxVal) {
    std::vector<int> cubics;
    for (int i = 0; i * i * i <= maxVal; ++i) {
        cubics.push_back(i * i * i);
    }
    return cubics;
}

// Function to generate all tetrahedral numbers up to maxVal
std::vector<int> generateTetrahedralNumbers(int maxVal) {
    std::vector<int> tetrahedrals;
    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= maxVal; ++i) {
        tetrahedrals.push_back(i * (i + 1) * (i + 2) / 6);
    }
    return tetrahedrals;
}

// Function to find the maximum sum of a cubic and a tetrahedral number <= target
int maxSumOfCubicAndTetrahedral(int target, const std::vector<int>& cubics, const std::vector<int>& tetrahedrals) {
    int maxSum = 0;
    for (int cubic : cubics) {
        if (cubic > target) break;
        auto it = std::upper_bound(tetrahedrals.begin(), tetrahedrals.end(), target - cubic);
        if (it != tetrahedrals.begin()) {
            --it;
            maxSum = std::max(maxSum, cubic + *it);
        }
    }
    return maxSum;
}

int main() {
    int maxVal = 151200;
    std::vector<int> cubics = generateCubicNumbers(maxVal);
    std::vector<int> tetrahedrals = generateTetrahedralNumbers(maxVal);

    int input;
    while (std::cin >> input && input != 0) {
        std::cout << maxSumOfCubicAndTetrahedral(input, cubics, tetrahedrals) << std::endl;
    }

    return 0;
}
