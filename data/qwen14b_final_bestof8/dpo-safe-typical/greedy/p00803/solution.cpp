#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    const int max_value = 151200;
    vector<int> cubes;
    vector<int> tetrahedrals;

    // Precompute cubes
    for (int i = 0; i * i * i <= max_value; ++i) {
        cubes.push_back(i * i * i);
    }

    // Precompute tetrahedrals
    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= max_value; ++i) {
        tetrahedrals.push_back(i * (i + 1) * (i + 2) / 6);
    }

    int a;
    while (scanf("%d", &a), a) {
        int ret = 0;
        for (int i = 0; i < cubes.size(); ++i) {
            if (cubes[i] > a) break;
            auto it = upper_bound(tetrahedrals.begin(), tetrahedrals.end(), a - cubes[i]);
            if (it != tetrahedrals.begin()) {
                --it;
                ret = max(ret, cubes[i] + *it);
            }
        }
        printf("%d\n", ret);
    }

    return 0;
}
