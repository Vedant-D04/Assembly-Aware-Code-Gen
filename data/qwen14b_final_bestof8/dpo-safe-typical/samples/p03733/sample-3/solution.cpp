#include <bits/stdc++.h>
using namespace std;

typedef long long int LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    LL n, T;
    cin >> n >> T;

    LL t[200001];
    for (LL i = 0; i < n; ++i) {
        cin >> t[i];
    }

    t[n] = 1000000000000LL;

    LL ans = 0;
    for (LL i = 0; i < n; ++i) {
        ans += min(t[i + 1] - t[i], T);
    }

    cout << ans << '\n';

    return 0;
}
