#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MOD = 1e9 + 7;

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

ll fact[100001];
ll invFact[100001];

void precompute() {
    fact[0] = 1;
    for (int i = 1; i <= 100000; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }
    invFact[100000] = modInverse(fact[100000], MOD);
    for (int i = 99999; i >= 0; --i) {
        invFact[i] = invFact[i + 1] * (i + 1) % MOD;
    }
}

ll nCr(int n, int r) {
    if (r > n) return 0;
    return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    vector<int> blackIndices;
    for (int i = 0; i < 2 * N; ++i) {
        if (S[i] == 'B') {
            blackIndices.push_back(i);
        }
    }

    int k = blackIndices.size();
    if (k % 2 != 0) {
        cout << 0 << '\n';
        return 0;
    }
    k /= 2;

    precompute();

    ll result = 0;
    for (int i = 0; i <= k; ++i) {
        ll waysToChoosePairs = nCr(k, i) * nCr(2 * N - 2 * k, k - i) % MOD;
        result = (result + waysToChoosePairs) % MOD;
    }

    cout << result << '\n';

    return 0;
}
