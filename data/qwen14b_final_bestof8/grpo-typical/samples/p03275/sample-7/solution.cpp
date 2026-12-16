#include <bits/stdc++.h>
using namespace std;

const int MN = 100005;
int n, m, a[MN], b[MN], c[MN];
int t[MN << 1];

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
    long long cnt = 0;
    for (int i = 1; i <= n; ++i)
        c[i] = c[i - 1] + (a[i] >= x ? 1 : -1);
    memset(t, 0, sizeof t);
    for (int i = 1; i <= n; ++i) {
        C(c[i - 1] + MN);
        cnt += G(c[i] + MN);
    }
    return cnt * 4 >= 1LL * n * (n + 1);
}

int main() {
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    
    for (int i = 1; i <= n; ++i)
        b[i] = a[i];
    
    sort(b + 1, b + n + 1);
    m = unique(b + 1, b + n + 1) - b - 1;
    
    int l = 1, r = m, ans = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(b[mid]))
            ans = mid, l = mid + 1;
        else
            r = mid - 1;
    }
    
    cout << b[ans] << "\n";
    return 0;
}
