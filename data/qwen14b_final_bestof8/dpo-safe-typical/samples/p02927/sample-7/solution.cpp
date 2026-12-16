#include <cstdio>

int main() {
    int M, D;
    scanf("%d%d", &M, &D);

    int count = 0;
    for (int m = 1; m <= M; ++m) {
        int d_start = 20; // Start from the smallest two-digit number with digits >= 2
        if (m > 9) {
            d_start = 22; // If month is greater than 9, start from 22 since d10*2 will be at least 22
        }
        for (int d = d_start; d <= D; d += 10) {
            int d10 = d / 10;
            for (int d1 = 2; d1 <= 9; ++d1) {
                if (d1 * d10 == m) {
                    ++count;
                }
            }
        }
    }

    printf("%d\n", count);
    return 0;
}
