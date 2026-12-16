#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 1e9 + 7;

ll modPow(ll base, ll exp) {
    ll result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1)
            result = (result * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string S;
    cin >> S;

    if (S[0] == 'W' || S[2 * N - 1] == 'W') {
        cout << 0 << '\n';
        return 0;
    }

    int flips = 0;
    ll ans = 1;

    for (int i = 1; i < 2 * N; ++i) {
        if (S[i] != S[i - 1]) {
            ++flips;
        } else {
            ans = (ans * flips) % MOD;
            --flips;
        }
    }

    if (flips != 0) {
        cout << 0 << '\n';
        return 0;
    }

    for (int i = 1; i <= N; ++i) {
        ans = (ans * i) % MOD;
    }

    cout << ans << '\n';
}
