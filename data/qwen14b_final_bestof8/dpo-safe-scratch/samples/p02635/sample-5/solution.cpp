#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;

// Function to compute x^y % p
ll power(ll x, ll y, ll p) {
    ll res = 1;
    x = x % p;
    while (y > 0) {
        if (y & 1)
            res = (res * x) % p;
        y = y >> 1;
        x = (x * x) % p;
    }
    return res;
}

// Function to compute nCr % p using Fermat's Little Theorem
ll modInverse(ll n, ll p) {
    return power(n, p - 2, p);
}

ll nCr(ll n, ll r, ll p) {
    if (r > n)
        return 0;
    ll C[n + 1][r + 1];
    for (ll i = 0; i <= n; i++) {
        for (ll j = 0; j <= min(i, r); j++) {
            if (j == 0 || j == i)
                C[i][j] = 1;
            else
                C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % p;
        }
    }
    return C[n][r];
}

int main() {
    string s;
    ll k;
    cin >> s >> k;
    ll n = s.size();
    ll zeros = 0, ones = 0;
    for (char c : s) {
        if (c == '0') zeros++;
        else ones++;
    }
    ll result = nCr(n, zeros, MOD);
    cout << result << endl;
    return 0;
}
