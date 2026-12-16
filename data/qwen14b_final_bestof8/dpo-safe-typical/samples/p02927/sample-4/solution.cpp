#include <cstdio>

int main() {
    int mm, dd;
    scanf("%d%d", &mm, &dd);

    int sum = 0;
    for (int d1 = 2; d1 <= 9; ++d1) {
        for (int d10 = 2; d10 <= 9; ++d10) {
            int product = d1 * d10;
            if (product > mm) break;
            for (int m = product; m <= mm; m += d10) {
                if (m <= mm) {
                    int d = d10 * 10 + d1;
                    if (d <= dd) {
                        ++sum;
                    }
                }
            }
        }
    }

    printf("%d\n", sum);
    return 0;
}
