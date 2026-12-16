#include <bits/stdc++.h>
#define ll long long
#define MN 100005

int n, a[MN], b[MN], c[MN];
int t[MN << 1];

inline void C(int x) {
    for (; x < MN * 2; x += x & -x) t[x]++;
}

inline int G(int x) {
    int res = 0;
    for (; x; x -= x & -x) res += t[x];
    return res;
}

inline bool check(int x) {
    ll cnt = 0;
    register int i;
    for (i = 1; i <= n; ++i) c[i] = c[i - 1] + (a[i] >= x ? 1 : -1);
    memset(t, 0, sizeof t);
    for (i = 1; i <= n; ++i) {
        C(c[i - 1] + MN);
        cnt += G(c[i] + MN);
    }
    return cnt * 4 >= 1LL * n * (n + 1);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> n;
    for (int i = 1; i <= n; ++i) std::cin >> a[i];
    for (int i = 1; i <= n; ++i) b[i] = a[i];
    std::sort(b + 1, b + n + 1);
    int m = std::unique(b + 1, b + n + 1) - b - 1;

    int l = 1, r = m, ans = 0;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (check(b[mid])) ans = mid, l = mid + 1;
        else r = mid - 1;
    }
    std::cout << b[ans] << '\n';
    return 0;
}
