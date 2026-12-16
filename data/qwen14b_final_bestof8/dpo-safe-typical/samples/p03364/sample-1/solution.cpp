#include <cstdio>
using namespace std;

char s[600][301];

int main() {
    int n, ans = 0, i, j, k, l;

    scanf("%d", &n);

    for (i = 0; i < n; i++) scanf("%s", s[i]);

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) s[i + n][j] = s[i][j];
    }

    for (i = 0; i < n; i++) {
        bool f = true;

        for (j = 0; j < n; j++) {
            for (k = 0; k < n; k += 4) {
                l = k + 3;
                if (l < n) {
                    if (s[i + j][k] != s[i + k][j] || s[i + j][k + 1] != s[i + k + 1][j] ||
                        s[i + j][k + 2] != s[i + k + 2][j] || s[i + j][l] != s[i + l][j]) {
                        f = false;
                        break;
                    }
                } else if (k < n) {
                    for (; k < n; k++) {
                        if (s[i + j][k] != s[i + k][j]) {
                            f = false;
                            break;
                        }
                    }
                }
                if (!f) break;
            }
            if (!f) break;
        }

        if (f) ans += n;
    }

    printf("%d\n", ans);

    return 0;
}
