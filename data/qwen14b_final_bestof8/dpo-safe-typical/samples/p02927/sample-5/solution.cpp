#include <bits/stdc++.h>
using namespace std;

int main() {
    int mm, dd;
    scanf("%d%d", &mm, &dd);
    int sum = 0;
    for (int m = 1; m <= mm; ++m) {
        int min_d = max(22, m * 10);
        int max_d = min(dd, m * 99 / 10);
        if (min_d > max_d) continue;
        for (int d = min_d; d <= max_d; ++d) {
            int d1 = d % 10;
            int d10 = d / 10;
            if (d1 * d10 == m) {
                ++sum;
            }
        }
    }
    printf("%d\n", sum);
    return 0;
}
