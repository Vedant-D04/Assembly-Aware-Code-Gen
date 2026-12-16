#include <cstdio>
#include <algorithm>
using namespace std;

int table[97];

int main() {
    // Precompute the tetrahedral numbers
    for (int i = 0; i < 96; ++i) {
        table[i] = (i * (i + 1) * (i + 2)) / 6;
    }

    int a;
    while (scanf("%d", &a) && a > 0) {
        int ret = 0;
        int maxCubic = static_cast<int>(cbrt(a));
        for (int i = 0; i <= maxCubic; ++i) {
            int cubic = i * i * i;
            int target = a - cubic;
            int idx = upper_bound(table, table + 96, target) - table;
            ret = max(ret, cubic + table[idx - 1]);
        }
        printf("%d\n", ret);
    }
}
