#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll modpow(ll base, ll exp) {
    ll res = 1;
    while (exp > 0) {
        if (exp & 1) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    string S;
    cin >> N >> S;

    vector<int> black_positions;
    for (int i = 0; i < 2 * N; ++i) {
        if (S[i] == 'B') {
            black_positions.push_back(i);
        }
    }

    int M = black_positions.size();
    if (M != 2 * N) {
        cout << 0 << endl;
        return 0;
    }

    vector<vector<ll>> dp(N + 1, vector<ll>(N + 1, 0));
    dp[0][0] = 1;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= i; ++j) {
            dp[i + 1][j] = (dp[i + 1][j] + dp[i][j]) % MOD;
            if (j > 0) {
                dp[i + 1][j] = (dp[i + 1][j] + dp[i][j - 1]) % MOD;
            }
        }
    }

    ll result = dp[N][N];
    for (int i = 0; i < N; ++i) {
        result = result * modpow(2, N - i - 1) % MOD;
    }

    cout << result << endl;
    return 0;
}
