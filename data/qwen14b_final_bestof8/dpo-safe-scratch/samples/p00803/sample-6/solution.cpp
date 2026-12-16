#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    // Precompute cubic numbers up to 151200
    vector<int> cubes;
    for (int i = 0; i * i * i <= 151200; ++i) {
        cubes.push_back(i * i * i);
    }

    // Precompute tetrahedral numbers up to 151200
    vector<int> tetrahedrals;
    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= 151200; ++i) {
        tetrahedrals.push_back(i * (i + 1) * (i + 2) / 6);
    }

    int input;
    while (cin >> input && input != 0) {
        int maxFuel = 0;
        for (int cube : cubes) {
            if (cube > input) break;
            int remaining = input - cube;
            auto it = upper_bound(tetrahedrals.begin(), tetrahedrals.end(), remaining);
            if (it != tetrahedrals.begin()) {
                int tetrahedral = *(--it);
                int total = cube + tetrahedral;
                maxFuel = max(maxFuel, total);
            }
        }
        cout << maxFuel << endl;
    }

    return 0;
}
