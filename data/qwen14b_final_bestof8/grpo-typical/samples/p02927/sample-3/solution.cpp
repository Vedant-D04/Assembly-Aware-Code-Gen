#include <cstdio>

int main() {
    int mm, dd;
    scanf("%d%d", &mm, &dd);
    int sum = 0;

    for (int m = 1; m <= mm; ++m) {
        for (int d = 20; d <= dd; d += 10) { // Start from 20 to ensure d10 >= 2
            int d10 = d / 10;
            for (int d1 = 2; d1 <= 9; ++d1) {
                if (d1 * d10 == m) {
                    ++sum;
                }
            }
        }
    }

    printf("%d\n", sum);
    return 0;
}
