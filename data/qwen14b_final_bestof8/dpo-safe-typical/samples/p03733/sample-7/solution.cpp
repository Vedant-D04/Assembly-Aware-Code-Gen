#include <bits/stdc++.h>
using namespace std;

typedef long long LL;

const int MAX_N = 200001;
LL t[MAX_N];
LL n, T;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> T;
    for (int i = 0; i < n; ++i) {
        cin >> t[i];
    }
    t[n] = 1000000000000LL;

    LL ans = 0;
    for (int i = 0; i < n; i += 2) {
        LL diff1 = min(t[i + 1] - t[i], T);
        LL diff2 = (i + 2 < n) ? min(t[i + 2] - t[i + 1], T) : 0;
        ans += diff1 + diff2;
    }

    cout << ans << '\n';

    return 0;
}
