#include <stdio.h>
#include <algorithm>

using namespace std;

int table[97];

int main() {
    // Precompute tetrahedral numbers
    for (int i = 0; i < 96; ++i) {
        table[i + 1] = (i + 1) * (i + 2) * (i + 3) / 6;
    }

    int a;
    while (scanf("%d", &a), a) {
        int ret = 0;
        for (int i = 0; i * i * i <= a; ++i) {
            int cubic = i * i * i;
            int remaining = a - cubic;
            int idx = upper_bound(table, table + 97, remaining) - table;
            ret = max(ret, cubic + table[idx - 1]);
        }
        printf("%d\n", ret);
    }
}
