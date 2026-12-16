#include <stdio.h>
#include <algorithm>

using namespace std;

const int max_input = 151200;
int cubes[101];
int tetrahedrons[97];

int main() {
    // Precompute cubic numbers
    for (int i = 0; i <= 100; ++i) {
        cubes[i] = i * i * i;
    }

    // Precompute tetrahedral numbers
    for (int i = 0; i < 97; ++i) {
        tetrahedrons[i] = (i + 1) * (i + 2) * (i + 3) / 6;
    }

    int a;
    while (scanf("%d", &a), a) {
        int ret = 0;
        int i = 0;
        while (cubes[i] <= a) {
            int target = a - cubes[i];
            int left = 0, right = 96;
            while (left < right) {
                int mid = (left + right + 1) >> 1;
                if (tetrahedrons[mid] > target) {
                    right = mid - 1;
                } else {
                    left = mid;
                }
            }
            ret = max(ret, cubes[i] + tetrahedrons[left]);
            ++i;
        }
        printf("%d\n", ret);
    }
    return 0;
}
