#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll mod_inverse(ll a, ll m) {
    ll m0 = m, t, q;
    ll x0 = 0, x1 = 1;
    if (m == 1) return 0;
    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    if (x1 < 0) x1 += m0;
    return x1;
}

ll nCr(ll n, ll r, ll p) {
    if (r > n) return 0;
    ll res = 1;
    for (ll i = 0; i < r; ++i) {
        res = res * (n - i) % p;
        res = res * mod_inverse(i + 1, p) % p;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string S;
    cin >> S;

    int black_count = 0;
    for (char c : S) {
        if (c == 'B') ++black_count;
    }

    // If the number of black squares is odd, it's impossible to make all squares white
    if (black_count % 2 != 0) {
        cout << 0 << '\n';
        return 0;
    }

    int half_black = black_count / 2;
    int ways = 1;

    // Calculate the number of ways to choose half_black pairs from N positions
    for (int i = 0; i < half_black; ++i) {
        ways = ways * (N - i) % MOD;
        ways = ways * mod_inverse(i + 1, MOD) % MOD;
    }

    cout << ways << '\n';
    return 0;
}
