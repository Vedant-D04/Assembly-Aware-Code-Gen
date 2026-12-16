#include <iostream>
#include <vector>
using namespace std;

int main() {
    // Precompute all possible cubic and tetrahedral numbers up to 151200
    vector<int> cubes;
    vector<int> tetrahedrons;
    
    int max_value = 151200;
    for (int i = 0; i * i * i <= max_value; ++i) {
        cubes.push_back(i * i * i);
    }
    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= max_value; ++i) {
        tetrahedrons.push_back(i * (i + 1) * (i + 2) / 6);
    }

    // Process each input number
    int n;
    while (cin >> n && n != 0) {
        int max_sum = 0;
        for (int cube : cubes) {
            if (cube > n) break;
            auto it = upper_bound(tetrahedrons.begin(), tetrahedrons.end(), n - cube);
            if (it != tetrahedrons.begin()) {
                int tetrahedron = *(--it);
                max_sum = max(max_sum, cube + tetrahedron);
            }
        }
        cout << max_sum << endl;
    }

    return 0;
}
