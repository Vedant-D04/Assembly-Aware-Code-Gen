#include<bits/stdc++.h>
using namespace std;
unordered_map<int, bool> mp;
int n, a[14], ans[52], c;

int cal() {
    int res = 0;
    for (int i = 1; i < 14; ++i) {
        res = res * 5 + a[i];
    }
    return res;
}

bool dfs(int s, int d) {
    if (d == n) return true;
    int y = cal();
    if (mp.count(y)) return mp[y];
    for (int i = 13; i > 0; --i) {
        if (a[i] && ((s - i) & (i - 1)) == 0) { // Check divisibility using bitwise AND
            ans[d] = i;
            a[i]--;
            if (dfs(s - i, d + 1)) return mp[y] = true;
            a[i]++;
        }
    }
    return false;
}

int main() {
    while (cin >> n, n) {
        memset(a, 0, sizeof(a));
        mp.clear();
        c = 0;
        for (int i = 0, b; i < n; ++i) {
            scanf("%d", &b);
            a[b]++;
            c += b;
        }
        if (dfs(c, 0)) {
            for (int i = n - 1; i >= 0; --i) {
                if (i != n - 1) printf(" ");
                printf("%d", ans[i]);
            }
        } else printf("No");
        printf("\n");
    }
    return 0;
}
