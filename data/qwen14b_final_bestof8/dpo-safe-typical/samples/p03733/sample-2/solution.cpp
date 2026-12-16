#include <bits/stdc++.h>
using namespace std;

typedef long long LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    LL n, T;
    cin >> n >> T;

    vector<LL> t(n);
    for(LL& ti : t) cin >> ti;

    t.push_back(1000000000000LL);

    LL ans = 0;
    for(size_t i = 0; i < t.size() - 1; ++i) {
        ans += min(t[i + 1] - t[i], T);
    }

    cout << ans << '\n';

    return 0;
}
