#include <cstdio>

int main() {
    int M, D;
    std::scanf("%d %d", &M, &D);

    int product_days = 0;
    for (int m = 1; m <= M; ++m) {
        for (int d = 22; d <= D && d < 100; d += 11) { // d must be a two-digit number with both digits >= 2
            int d10 = d / 10;
            int d1 = d % 10;
            if (d10 * d1 == m) {
                ++product_days;
            }
        }
    }

    std::printf("%d\n", product_days);
    return 0;
}
