#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n = 96;
    vector<int> cubes;
    for (int i = 0; i <= n; ++i) {
        cubes.push_back(i * i * i);
    }

    int m = 96;
    vector<int> tetrahedrons;
    for (int i = 0; i <= m; ++i) {
        tetrahedrons.push_back(i * (i + 1) * (i + 2) / 6);
    }

    vector<int> sums;
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= m; ++j) {
            sums.push_back(cubes[i] + tetrahedrons[j]);
        }
    }
    sort(sums.begin(), sums.end());

    int a;
    while (scanf("%d", &a), a > 0) {
        auto it = lower_bound(sums.begin(), sums.end(), a);
        if (it != sums.end()) {
            printf("%d\n", *it);
        } else {
            printf("%d\n", sums.back());
        }
    }

    return 0;
}
