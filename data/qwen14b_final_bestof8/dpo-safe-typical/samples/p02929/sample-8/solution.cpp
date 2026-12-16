#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 1000000007;

inline ll modmul(ll x, ll y) {
    return (__int128)x * y % MOD;
}

inline ll modpow(ll base, ll exp) {
    ll res = 1;
    while (exp) {
        if (exp & 1)
            res = modmul(res, base);
        base = modmul(base, base);
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string s;
    cin >> s;

    if (s[0] == 'W' || s.back() == 'W') {
        cout << 0 << '\n';
        return 0;
    }

    vector<ll> B(2 * N);
    B[0] = 1;
    for (int i = 1; i < 2 * N; ++i) {
        B[i] = (s[i - 1] == s[i]) ? -B[i - 1] : B[i - 1];
    }

    ll count = 1;
    ll ans = 1;
    for (int i = 1; i < 2 * N; ++i) {
        if (B[i] == 1)
            count++;
        else {
            ans = modmul(ans, count);
            count--;
        }
    }

    if (count != 0) {
        cout << 0 << '\n';
        return 0;
    }

    ans = modmul(ans, modpow(N, N));

    cout << ans << '\n';
}
