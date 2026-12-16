#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to generate all cubic numbers up to max_value
vector<int> generateCubicNumbers(int max_value) {
    vector<int> cubic_numbers;
    for (int i = 0; i * i * i <= max_value; ++i) {
        cubic_numbers.push_back(i * i * i);
    }
    return cubic_numbers;
}

// Function to generate all tetrahedral numbers up to max_value
vector<int> generateTetrahedralNumbers(int max_value) {
    vector<int> tetrahedral_numbers;
    for (int i = 0; (i * (i + 1) * (i + 2)) / 6 <= max_value; ++i) {
        tetrahedral_numbers.push_back((i * (i + 1) * (i + 2)) / 6);
    }
    return tetrahedral_numbers;
}

// Function to find the maximum number of fuel balls that can be stored
int findMaxFuelBalls(int target, const vector<int>& cubic_numbers, const vector<int>& tetrahedral_numbers) {
    int max_fuel_balls = 0;
    for (int cubic : cubic_numbers) {
        if (cubic > target) break;
        int remaining = target - cubic;
        auto it = lower_bound(tetrahedral_numbers.begin(), tetrahedral_numbers.end(), remaining);
        if (it != tetrahedral_numbers.end() && *it <= remaining) {
            max_fuel_balls = max(max_fuel_balls, cubic + *it);
        }
    }
    return max_fuel_balls;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAX_VALUE = 151200;
    vector<int> cubic_numbers = generateCubicNumbers(MAX_VALUE);
    vector<int> tetrahedral_numbers = generateTetrahedralNumbers(MAX_VALUE);

    int value;
    while (cin >> value && value != 0) {
        cout << findMaxFuelBalls(value, cubic_numbers, tetrahedral_numbers) << '\n';
    }

    return 0;
}
