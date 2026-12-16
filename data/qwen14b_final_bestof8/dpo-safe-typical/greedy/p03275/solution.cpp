#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MN = 100005;
int n, a[MN], b[MN];
multiset<int> ms;

inline bool check(int x) {
    ms.clear();
    ll cnt = 0;
    for (int i = 1; i <= n; ++i) {
        ms.insert(a[i]);
        if (*ms.begin() >= x) {
            cnt += i;
        }
    }
    return cnt * 4 >= 1LL * n * (n + 1);
}

int main() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        b[i] = a[i];
    }
    sort(b + 1, b + n + 1);
    int m = unique(b + 1, b + n + 1) - b - 1;
    int l = 1, r = m, ans = 0;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (check(b[mid])) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    cout << b[ans] << "\n";
}
