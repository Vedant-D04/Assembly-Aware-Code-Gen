#include <bits/stdc++.h>
using namespace std;

typedef long long LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    LL T;
    cin >> n >> T;

    vector<LL> t(n);
    for(int i = 0; i < n; ++i) {
        cin >> t[i];
    }
    t.push_back(LLONG_MAX);

    LL ans = 0;
    for(int i = 0; i < n; ++i) {
        ans += min(t[i + 1] - t[i], T);
    }

    cout << ans << '\n';

    return 0;
}
