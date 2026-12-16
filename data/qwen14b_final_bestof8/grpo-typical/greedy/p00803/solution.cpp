#include <stdio.h>
#include <algorithm>

using namespace std;

int main() {
    int table[97];
    int cubes[97];

    // Precompute tetrahedral numbers
    for (int i = 0; i < 96; i++) {
        table[i + 1] = (i + 1) * (i + 2) * (i + 3) / 6;
    }

    // Precompute cubic numbers
    for (int i = 0; i < 96; i++) {
        cubes[i] = i * i * i;
    }

    int a;
    while (scanf("%d", &a), a) {
        int ret = 0;
        for (int i = 0; cubes[i] <= a; i++) {
            int remaining = a - cubes[i];
            int j = upper_bound(table, table + 97, remaining) - table - 1;
            ret = max(ret, cubes[i] + table[j]);
        }
        printf("%d\n", ret);
    }
}
