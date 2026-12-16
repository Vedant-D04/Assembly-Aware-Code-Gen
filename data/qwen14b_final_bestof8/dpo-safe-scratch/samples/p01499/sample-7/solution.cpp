#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
typedef long long ll;

ll modpow(ll base, ll exp) {
    ll result = 1;
    for (; exp > 0;) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, T;
    cin >> N >> T;

    vector<int> D(N);
    for (int &d : D) cin >> d;

    vector<ll> dp(N + 1);
    dp[0] = 1;

    for (int i = 1; i <= N; ++i) {
        dp[i] = 0;
        for (int j = 0; j < i && j <= T; ++j) {
            if (D[i - 1] >= D[i - j - 1]) {
                dp[i] = (dp[i] + dp[i - j - 1]) % MOD;
            }
        }
    }

    cout << dp[N] << '\n';

    return 0;
}
