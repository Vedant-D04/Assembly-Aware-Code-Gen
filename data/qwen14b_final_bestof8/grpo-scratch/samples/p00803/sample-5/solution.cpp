#include <iostream>
#include <vector>

using namespace std;

// Function to compute cubic numbers up to a given limit
vector<int> computeCubicNumbers(int limit) {
    vector<int> cubics;
    int n = 0;
    while (true) {
        int cubic = n * n * n;
        if (cubic > limit) break;
        cubics.push_back(cubic);
        ++n;
    }
    return cubics;
}

// Function to compute tetrahedral numbers up to a given limit
vector<int> computeTetrahedralNumbers(int limit) {
    vector<int> tets;
    int n = 0;
    while (true) {
        int tet = n * (n + 1) * (n + 2) / 6;
        if (tet > limit) break;
        tets.push_back(tet);
        ++n;
    }
    return tets;
}

int main() {
    // Compute cubic and tetrahedral numbers up to 151200
    vector<int> cubics = computeCubicNumbers(151200);
    vector<int> tets = computeTetrahedralNumbers(151200);

    // Read input until a zero is encountered
    int input;
    while (cin >> input && input != 0) {
        int result = 0;
        // Try all combinations of cubic and tetrahedral numbers
        for (int cubic : cubics) {
            for (int tet : tets) {
                if (cubic + tet <= input) {
                    result = max(result, cubic + tet);
                }
            }
        }
        cout << result << endl;
    }

    return 0;
}
