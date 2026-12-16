#include <stdio.h>
#include <algorithm>

using namespace std;

int table[97];

int main() {
    for (int i = 0; i < 96; i++) {
        table[i + 1] = (i + 1) * (i + 2) * (i + 3) / 6;
    }

    int a;
    while (scanf("%d", &a), a) {
        int ret = 0;
        for (int i = 0; i * i * i <= a; i++) {
            int cube = i * i * i;
            int max_tetra = a - cube;
            int idx = upper_bound(table, table + 97, max_tetra) - table - 1;
            ret = max(ret, cube + table[idx]);
        }
        printf("%d\n", ret);
    }
}
