#include <cstdio>
#include <algorithm>
#include <vector>

using namespace std;

int main() {
    // Precompute cubic numbers up to the maximum value 151200
    vector<int> cubes;
    int i = 0;
    while (i * i * i <= 151200) {
        cubes.push_back(i * i * i);
        ++i;
    }

    // Precompute tetrahedral numbers up to the maximum value 151200
    vector<int> tetrahedrals;
    i = 0;
    while (true) {
        int t = i * (i + 1) * (i + 2) / 6;
        if (t > 151200) break;
        tetrahedrals.push_back(t);
        ++i;
    }

    int a;
    while (scanf("%d", &a) && a) {
        int ret = 0;
        for (int c : cubes) {
            if (c > a) break;
            auto it = upper_bound(tetrahedrals.begin(), tetrahedrals.end(), a - c);
            if (it != tetrahedrals.begin()) {
                ret = max(ret, c + *(--it));
            }
        }
        printf("%d\n", ret);
    }

    return 0;
}
