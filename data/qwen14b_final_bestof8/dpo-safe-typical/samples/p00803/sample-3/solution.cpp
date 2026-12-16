#include <cstdio>
#include <algorithm>
using namespace std;

const int MAX = 151201;
int cube[MAX];
int tetra[97];

int main() {
    // Precompute cubic numbers
    for (int i = 0; i * i * i < MAX; ++i) {
        cube[i] = i * i * i;
    }
    
    // Precompute tetrahedral numbers
    for (int i = 0; i <= 96; ++i) {
        tetra[i] = i * (i + 1) * (i + 2) / 6;
    }

    int a;
    while (scanf("%d", &a), a) {
        int ret = 0;
        int j = 96;
        for (int i = 0; cube[i] <= a && i <= 96; ++i) {
            // Binary search for tetrahedral number
            int l = 0, r = j;
            while (l < r) {
                int m = l + (r - l + 1) / 2;
                if (tetra[m] > a - cube[i]) {
                    r = m - 1;
                } else {
                    l = m;
                }
            }
            ret = max(ret, cube[i] + tetra[l]);
        }
        printf("%d\n", ret);
    }
}
