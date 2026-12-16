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
    
    int n;
    while (cin >> n && n > 0) {
        int max_sum = 0;
        for (int cube : cubes) {
            if (cube > n) break;
            auto it = upper_bound(tetrahedrons.begin(), tetrahedrons.end(), n - cube);
            if (it != tetrahedrons.begin()) {
                --it;
                max_sum = max(max_sum, cube + *it);
            }
        }
        cout << max_sum << endl;
    }
    return 0;
}
