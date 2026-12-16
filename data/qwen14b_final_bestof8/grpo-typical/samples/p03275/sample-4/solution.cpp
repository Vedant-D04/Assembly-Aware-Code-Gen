#include <bits/stdc++.h>
#define ll long long
#define MN 100005 
int n, m, a[MN], b[MN], c[MN];
int t[MN << 1];

void C(int x) {
    for (; x < MN * 2; x += (x & -x)) t[x]++;
}

int G(int x) {
    int res = 0;
    for (; x; x -= (x & -x)) res += t[x];
    return res;
}

inline bool check(int x) {
    ll cnt = 0;
    for (int i = 1; i <= n; ++i) c[i] = c[i - 1] + (a[i] >= x ? 1 : -1);
    std::fill(t, t + MN * 2, 0);
    for (int i = 1; i <= n; ++i) {
        C(c[i - 1] + MN);
        cnt += G(c[i] + MN);
    }
    return cnt * 4 >= (ll)n * (n + 1);
}

int main() {
    n = std::cin.get() - '0';
    while (std::isdigit(std::cin.peek())) {
        n = n * 10 + (std::cin.get() - '0');
    }
    for (int i = 1; i <= n; ++i) {
        a[i] = b[i] = std::cin.get() - '0';
        while (std::isdigit(std::cin.peek())) {
            a[i] = a[i] * 10 + (std::cin.get() - '0');
            b[i] = b[i] * 10 + (std::cin.get() - '0');
        }
    }
    std::sort(b + 1, b + n + 1);
    m = std::unique(b + 1, b + n + 1) - b - 1;
    int l = 1, r = m, ans = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(b[mid])) ans = mid, l = mid + 1;
        else r = mid - 1;
    }
    std::cout << b[ans] << "\n";
}
