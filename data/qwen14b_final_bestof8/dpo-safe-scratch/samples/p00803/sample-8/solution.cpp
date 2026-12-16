#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to generate all cubic numbers up to a given limit
vector<int> generateCubicNumbers(int limit) {
    vector<int> cubicNumbers;
    for (int i = 0; ; ++i) {
        int cube = i * i * i;
        if (cube > limit) break;
        cubicNumbers.push_back(cube);
    }
    return cubicNumbers;
}

// Function to generate all tetrahedral numbers up to a given limit
vector<int> generateTetrahedralNumbers(int limit) {
    vector<int> tetrahedralNumbers;
    for (int i = 0; ; ++i) {
        int tetrahedral = i * (i + 1) * (i + 2) / 6;
        if (tetrahedral > limit) break;
        tetrahedralNumbers.push_back(tetrahedral);
    }
    return tetrahedralNumbers;
}

// Function to find the maximum number that is the sum of a cubic and a tetrahedral number
int maxFuelBalls(int target) {
    vector<int> cubicNumbers = generateCubicNumbers(target);
    vector<int> tetrahedralNumbers = generateTetrahedralNumbers(target);

    int result = 0;
    for (int cubic : cubicNumbers) {
        for (int tetrahedral : tetrahedralNumbers) {
            if (cubic + tetrahedral <= target) {
                result = max(result, cubic + tetrahedral);
            }
        }
    }
    return result;
}

int main() {
    int input;
    while (cin >> input && input != 0) {
        cout << maxFuelBalls(input) << endl;
    }
    return 0;
}
