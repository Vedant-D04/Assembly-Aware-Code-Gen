#include <stdio.h>
int a[301][301], n;
int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            scanf(" %c", &a[i][j]);
    int ans = 0;
    for (int A = 0; A < n; ++A)
        for (int B = 0; B < n; ++B) {
            bool flag = true;
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j)
                    if (a[i][j] != a[(i + A - 1) % n + 1][(j + B - 1) % n + 1] || a[i][j] != a[(j + A - 1) % n + 1][(i + B - 1) % n + 1]) {
                        flag = false;
                        break;
                    }
            if (flag)
                ++ans;
        }
    printf("%d\n", ans);
    return 0;
}
