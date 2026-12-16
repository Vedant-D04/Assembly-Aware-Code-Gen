#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n;
vector<int> a, b, c, t(MN * 2);

void C(int x) {
    for (; x < MN * 2; x += x & -x)
        t[x]++;
}

int G(int x) {
    int res = 0;
    for (; x; x -= x & -x)
        res += t[x];
    return res;
}

bool check(int x) {
    ll cnt = 0;
    for (int i = 1; i <= n; ++i)
        c[i] = c[i - 1] + (a[i] >= x ? 1 : -1);
    memset(t.data(), 0, sizeof(int) * MN * 2);
    for (int i = 1; i <= n; ++i) {
        C(c[i - 1] + MN);
        cnt += G(c[i] + MN);
    }
    return cnt * 4 >= 1LL * n * (n + 1);
}

int main() {
    cin >> n;
    a.resize(n + 1);
    b.resize(n + 1);
    c.resize(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    b = a;
    sort(b.begin() + 1, b.end());
    auto it = unique(b.begin() + 1, b.end());
    int m = distance(b.begin() + 1, it) - 1;
    int l = 1, r = m, ans = 0;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (check(b[mid]))
            ans = mid, l = mid + 1;
        else
            r = mid - 1;
    }
    cout << b[ans] << '\n';
}
