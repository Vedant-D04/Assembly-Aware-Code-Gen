#include <bits/stdc++.h>
using namespace std;

constexpr int MAX_N = 52;
constexpr int MAX_RANK = 13;

int n, a[MAX_RANK + 1], ans[MAX_N];
bool mp[1 << (MAX_RANK * 3)]; // Cache for memoization

inline int cal() {
    int res = 0;
    for (int i = 1; i <= MAX_RANK; ++i) {
        res = res * 5 + a[i];
    }
    return res;
}

inline bool dfs(int s, int d) {
    if (d == n) return true;
    int y = cal();
    if (mp[y]) return true;
    for (int i = MAX_RANK; i > 0; --i) {
        if (a[i] && !(s % i)) {
            ans[d] = i;
            --a[i];
            if (dfs(s - i, d + 1)) {
                mp[y] = true;
                return true;
            }
            ++a[i];
        }
    }
    return false;
}

int main() {
    while (cin >> n, n) {
        memset(a, 0, sizeof(a));
        memset(mp, 0, sizeof(mp));
        int total_sum = 0;
        for (int i = 0, b; i < n; ++i) {
            scanf("%d", &b);
            ++a[b];
            total_sum += b;
        }
        if (dfs(total_sum, 0)) {
            for (int i = n - 1; i >= 0; --i) {
                if (i != n - 1) printf(" ");
                printf("%d", ans[i]);
            }
        } else {
            printf("No");
        }
        printf("\n");
    }
    return 0;
}
