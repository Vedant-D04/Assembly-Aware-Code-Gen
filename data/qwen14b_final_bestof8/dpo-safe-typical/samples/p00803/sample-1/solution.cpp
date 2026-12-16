#include <stdio.h>
#include <algorithm>
using namespace std;

const int maxLimit = 151200;
int cubes[54];  // Since 54^3 = 157464 > 151200
int tetrahedrons[97];  // Since 96*97*98/6 = 151200

void precompute() {
    for (int i = 0; i < 54; ++i) {
        cubes[i] = i * i * i;
    }
    for (int i = 0; i < 97; ++i) {
        tetrahedrons[i] = i * (i + 1) * (i + 2) / 6;
    }
}

int main() {
    precompute();
    
    int a;
    while (scanf("%d", &a) && a) {
        int ret = 0;
        for (int i = 0; cubes[i] <= a; ++i) {
            int remaining = a - cubes[i];
            if (remaining < 0) break;
            int j = upper_bound(tetrahedrons, tetrahedrons + 97, remaining) - tetrahedrons - 1;
            ret = max(ret, cubes[i] + tetrahedrons[j]);
        }
        printf("%d\n", ret);
    }
    return 0;
}
