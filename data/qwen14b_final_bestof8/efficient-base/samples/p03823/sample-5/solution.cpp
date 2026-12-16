#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll power(ll x, ll y) {
    if (y == 0) return 1;
    ll p = power(x, y / 2);
    p = (p * p) % MOD;
    if (y & 1) p = (p * x) % MOD;
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll A, B;
    cin >> N >> A >> B;
    vector<ll> S(N);
    for (auto &x : S) cin >> x;

    vector<int> dp(N + 1, 0);
    dp[0] = 1;

    for (int i = 0; i < N; ++i) {
        vector<int> new_dp(N + 1, 0);
        for (int j = 0; j <= N; ++j) {
            if (dp[j] == 0) continue;
            if (j + 1 <= N && S[i] - S[j] >= A) {
                new_dp[j + 1] = (new_dp[j + 1] + dp[j]) % MOD;
            }
            if (j > 0 && S[i] - S[j - 1] >= B) {
                new_dp[j - 1] = (new_dp[j - 1] + dp[j]) % MOD;
            }
        }
        swap(dp, new_dp);
    }

    int result = 0;
    for (int j = 0; j <= N; ++j) {
        result = (result + dp[j]) % MOD;
    }

    cout << result << "\n";
    return 0;
}
