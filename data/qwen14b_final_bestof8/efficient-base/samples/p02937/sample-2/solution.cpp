#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    ll n = s.size();
    ll m = t.size();

    vector<ll> next(m + 1, -1);
    for (ll j = 0; j < m; ++j) {
        ll k = next[j];
        while (k != -1 && t[k + 1] != t[j + 1]) {
            k = next[k];
        }
        if (t[k + 1] == t[j + 1]) {
            next[j + 1] = k + 1;
        }
    }

    ll ans = -1;
    ll k = -1;
    for (ll i = 0; i < 10000000000LL; ++i) {
        ll pos = i % n;
        while (k != -1 && s[pos] != t[k + 1]) {
            k = next[k];
        }
        if (s[pos] == t[k + 1]) {
            ++k;
        }
        if (k == m - 1) {
            ans = i + 1;
            break;
        }
    }

    cout << ans << '\n';

    return 0;
}
