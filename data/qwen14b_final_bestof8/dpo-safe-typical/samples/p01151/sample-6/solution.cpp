#include <bits/stdc++.h>
using namespace std;

inline int cal(int a[]) {
    return a[1] * 5 + a[2] * 25 + a[3] * 125 + a[4] * 625 + a[5] * 3125 + a[6] * 15625 + a[7] * 78125 +
           a[8] * 390625 + a[9] * 1953125 + a[10] * 9765625 + a[11] * 48828125 + a[12] * 244140625;
}

inline bool dfs(int s, int d, int a[], int ans[]) {
    if (d == s) return true;
    for (int i = 13; i > 0; --i) {
        if (a[i] && (s - i) % i == 0) {
            ans[d] = i;
            --a[i];
            if (dfs(s - i, d + 1, a, ans)) return true;
            ++a[i];
        }
    }
    return false;
}

int main() {
    int n, a[14] = {}, ans[52] = {}, c = 0;
    while (cin >> n && n) {
        fill(a + 1, a + 13, 0);
        for (int i = 0, b; i < n; ++i) {
            scanf("%d", &b);
            ++a[b];
            c += b;
        }
        if (dfs(c, 0, a, ans)) {
            for (int i = n - 1; i >= 0; --i) {
                if (i != n - 1) putchar(' ');
                printf("%d", ans[i]);
            }
        } else {
            printf("No");
        }
        putchar('\n');
    }
    return 0;
}
