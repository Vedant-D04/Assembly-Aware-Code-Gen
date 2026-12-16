#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<int> cubes;
    vector<int> tetrahedrons;

    // Precompute cubic numbers up to 151200
    for (int i = 0; i * i * i <= 151200; ++i) {
        cubes.push_back(i * i * i);
    }

    // Precompute tetrahedral numbers up to 151200
    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= 151200; ++i) {
        tetrahedrons.push_back(i * (i + 1) * (i + 2) / 6);
    }

    int input;
    while (cin >> input && input != 0) {
        int result = 0;
        for (int cube : cubes) {
            if (cube > input) break;
            int remaining = input - cube;
            auto it = upper_bound(tetrahedrons.begin(), tetrahedrons.end(), remaining);
            if (it != tetrahedrons.begin()) {
                int tetrahedron = *(--it);
                result = max(result, cube + tetrahedron);
            }
        }
        cout << result << endl;
    }

    return 0;
}
