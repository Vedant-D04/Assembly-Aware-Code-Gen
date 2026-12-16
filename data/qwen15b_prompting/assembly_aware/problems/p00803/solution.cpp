#include <iostream>
#include <cmath>

// Function to calculate the cube root of a number
int cubeRoot(int x) {
    return static_cast<int>(std::cbrt(x));
}

// Function to calculate the tetrahedral number of a number
int tetrahedralNumber(int x) {
    return x * (x + 1) * (x + 2) / 6;
}

// Function to find the maximum sum of a cubic and tetrahedral number less than or equal to x
int maxSum(int x) {
    int maxCubic = cubeRoot(x);
    int maxTetrahedral = tetrahedralNumber(maxCubic);

    // Check if the sum of a cubic and tetrahedral number equals x
    if (maxCubic * maxCubic * maxCubic + maxTetrahedral == x) {
        return x;
    }

    // Find the maximum sum by subtracting the smaller number from x
    return x - std::min(maxCubic * maxCubic * maxCubic, maxTetrahedral);
}

int main() {
    int input;
    while ((std::cin >> input) && input != 0) {
        std::cout << maxSum(input) << std::endl;
    }
    return 0;
}
