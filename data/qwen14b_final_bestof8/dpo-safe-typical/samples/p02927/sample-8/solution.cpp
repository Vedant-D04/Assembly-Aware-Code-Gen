#include <cstdio>

int main() {
    short mm, dd;
    scanf("%hd%hd", &mm, &dd);
    short sum = 0;
    for (short m = 1; m <= mm; ++m) {
        for (short d = 22; d <= 99; ++d) { // Start from 22 to ensure d1 and d10 >= 2
            short d1 = d % 10;
            short d10 = d / 10;
            if (d1 * d10 == m) {
                ++sum;
            }
        }
    }
    printf("%hd\n", sum);
    return 0;
}
