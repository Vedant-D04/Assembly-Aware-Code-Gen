#include <iostream>
#include <cmath>

// Function to calculate the cube root of a number
int cubeRoot(int num) {
    return static_cast<int>(std::cbrt(num));
}

// Function to calculate the tetrahedral number of a number
int tetrahedralNumber(int num) {
    return num * (num + 1) * (num + 2) / 6;
}

// Function to find the maximum sum of a cubic and tetrahedral number less than or equal to a given number
int maxSum(int num) {
    int maxCubic = cubeRoot(num);
    int maxTetrahedral = tetrahedralNumber(maxCubic);

    // Check if the sum of the largest cubic and tetrahedral numbers is less than or equal to the given number
    if (maxCubic * maxCubic * maxCubic + maxTetrahedral <= num) {
        return maxCubic * maxCubic * maxCubic + maxTetrahedral;
    } else {
        // Find the largest cubic number less than or equal to the given number
        while (cubeRoot(num) > maxCubic) {
            maxCubic--;
        }
        // Calculate the sum of the largest cubic number and the next tetrahedral number
        return maxCubic * maxCubic * maxCubic + tetrahedralNumber(maxCubic + 1);
    }
}

int main() {
    int num;
    while ((std::cin >> num) && num != 0) {
        std::cout << maxSum(num) << std::endl;
    }
    return 0;
}
