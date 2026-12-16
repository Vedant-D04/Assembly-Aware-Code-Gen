#include <stdio.h>
#include <algorithm>

using namespace std;

int cubes[54]; // Precomputed cubic numbers (0^3 to 53^3)
int tetras[97]; // Precomputed tetrahedral numbers (0 to 96)

int main() {
    for (int i = 0; i < 54; ++i) {
        cubes[i] = i * i * i;
    }
    for (int i = 0; i < 97; ++i) {
        tetras[i] = i * (i + 1) * (i + 2) / 6;
    }

    int a;
    while (scanf("%d", &a), a) {
        int ret = 0;
        for (int i = 0; cubes[i] <= a; ++i) {
            int remaining = a - cubes[i];
            auto it = std::lower_bound(tetras, tetras + 97, remaining);
            int t = it - tetras;
            if (t < 97 && tetras[t] <= remaining) {
                ret = max(ret, cubes[i] + tetras[t]);
            }
        }
        printf("%d\n", ret);
    }

    return 0;
}
