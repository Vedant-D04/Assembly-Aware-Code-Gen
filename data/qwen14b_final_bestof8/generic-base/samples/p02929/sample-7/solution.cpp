#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string S;
    cin >> S;

    vector<ll> dp(2 * N + 1, 0);
    dp[0] = 1;

    for (int i = 0; i < 2 * N; ++i) {
        for (int j = i + 1; j <= 2 * N; ++j) {
            if ((j - i) % 2 == 1 && (S[i] != S[j - 1])) {
                dp[j] = (dp[j] + dp[i]) % MOD;
            }
        }
    }

    cout << dp[2 * N] << '\n';

    return 0;
}
