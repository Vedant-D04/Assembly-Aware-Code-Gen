#include <stdio.h>
#include <algorithm>

using namespace std;

int main() {
    int maxCubic = 53; // 53^3 = 148877 < 151200 < 54^3 = 157464
    int maxTetra = 95; // 95 * 96 * 97 / 6 = 147440 < 151200 < 96 * 97 * 98 / 6 = 151200

    int cubicTable[maxCubic + 1];
    int tetraTable[maxTetra + 1];

    for (int i = 0; i <= maxCubic; ++i) {
        cubicTable[i] = i * i * i;
    }

    for (int i = 0; i <= maxTetra; ++i) {
        tetraTable[i] = i * (i + 1) * (i + 2) / 6;
    }

    int a;
    while (scanf("%d", &a), a) {
        int ret = 0;
        for (int i = 0; i <= maxCubic && cubicTable[i] <= a; ++i) {
            int remaining = a - cubicTable[i];
            for (int j = maxTetra; j >= 0 && tetraTable[j] <= remaining; --j) {
                ret = max(ret, cubicTable[i] + tetraTable[j]);
                break; // Since tetraTable is sorted in descending order, the first valid j is the largest
            }
        }
        printf("%d\n", ret);
    }
}
