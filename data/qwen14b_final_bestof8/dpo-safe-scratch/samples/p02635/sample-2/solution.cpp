#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;

ll modInverse(ll a, ll m) {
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

ll nCrMod(ll n, ll r, ll p) {
    if (r > n - r) r = n - r;
    ll C[r + 1];
    memset(C, 0, sizeof(C));
    C[0] = 1;
    for (ll i = 1; i <= n; i++) {
        for (ll j = min(i, r); j > 0; j--)
            C[j] = (C[j] + C[j - 1]) % p;
    }
    return C[r];
}

int main() {
    string S;
    ll K;
    cin >> S >> K;
    
    ll n0 = 0, n1 = 0;
    for (char c : S) {
        if (c == '0') n0++;
        else n1++;
    }
    
    ll result = 0;
    for (ll k = 0; k <= K; k++) {
        result = (result + nCrMod(n0 + k, n0, MOD)) % MOD;
    }
    
    cout << result << endl;
    return 0;
}
