#include <cstdio>
int n, ans;
char s[36];
int main() {
    scanf("%d %s", &n, s);
    for (int i = 0; i < 1 << n; i++) {
        int j, k;
        for (j = 0, k = n - 1; j < n; j++, k--) {
            if (((i >> j) & 1) != ((i >> k) & 1)) break;
        }
        if (j == n) ans++;
    }
    printf("%d", ans);
}
