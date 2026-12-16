#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 998244353;

ll power(ll x, ll y) {
    ll res = 1;
    x = x % MOD;
    while (y > 0) {
        if (y & 1)
            res = (res * x) % MOD;
        y = y >> 1;
        x = (x * x) % MOD;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    ll K;
    cin >> S >> K;

    int n = S.size();
    int zeros = 0, ones = 0;
    for (char c : S) {
        if (c == '0') zeros++;
        else ones++;
    }

    // Calculate binomial coefficient C(zeros + ones, ones)
    vector<ll> fact(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    vector<ll> inv_fact(n + 1, 1);
    inv_fact[n] = power(fact[n], MOD - 2);
    for (int i = n - 1; i >= 1; --i) {
        inv_fact[i] = inv_fact[i + 1] * (i + 1) % MOD;
    }

    ll result = fact[zeros + ones] * inv_fact[zeros] % MOD * inv_fact[ones] % MOD;
    cout << result << '\n';

    return 0;
}
