#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    if (count(S.begin(), S.end(), 'B') != N) {
        cout << "0\n";
        return 0;
    }

    vector<ll> fact(N + 1, 1), invFact(N + 1, 1);
    for (int i = 2; i <= N; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
        invFact[i] = modInverse(fact[i], MOD);
    }

    ll ans = fact[N];
    vector<int> positions;
    for (int i = 0; i < 2 * N; ++i) {
        if (S[i] == 'B') positions.push_back(i);
    }

    int balance = 0;
    for (int i = 0; i < N; ++i) {
        int mid = (positions[i] + positions[N - i - 1]) / 2;
        if (mid < positions[i]) {
            balance++;
        } else if (mid > positions[N - i - 1]) {
            balance--;
        }
        ans = ans * invFact[abs(balance)] % MOD;
    }

    cout << ans << "\n";
    return 0;
}
