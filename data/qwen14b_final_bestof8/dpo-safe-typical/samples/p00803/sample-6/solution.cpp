#include <cstdio>
#include <vector>
#include <algorithm>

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

    int a;
    while (scanf("%d", &a), a) {
        int max_value = 0;
        for (int cube : cubes) {
            if (cube > a) break;
            auto it = lower_bound(tetrahedrals.begin(), tetrahedrals.end(), a - cube);
            if (it != tetrahedrals.end()) {
                int sum = cube + *it;
                if (sum > max_value) max_value = sum;
            }
        }
        printf("%d\n", max_value);
    }
}
