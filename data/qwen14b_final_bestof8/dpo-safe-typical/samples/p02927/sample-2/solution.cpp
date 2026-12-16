#include <cstdio>

int main() {
    int M, D;
    scanf("%d%d", &M, &D);

    int count = 0;
    for (int m = 1; m <= M; ++m) {
        for (int d = 22; d <= D && d / 10 <= m; d += 10) {
            if ((d / 10) * (d % 10) == m) {
                count += d % 10 >= 2 ? 1 : 0;
            }
        }
    }

    printf("%d\n", count);
    return 0;
}
