#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    long long A, B;
    cin >> N >> A >> B;

    vector<long long> S(N);
    for (int i = 0; i < N; ++i) {
        cin >> S[i];
    }

    vector<int> dp(N + 1, 0);
    dp[0] = 1;

    for (int i = 1; i <= N; ++i) {
        for (int j = i; j > 0; --j) {
            if (S[i - 1] - S[j - 1] >= A) {
                dp[i] = (dp[i] + dp[j - 1]) % MOD;
            }
        }
        for (int j = i; j > 0; --j) {
            if (S[i - 1] - S[j - 1] >= B) {
                dp[i] = (dp[i] - dp[j - 1] + MOD) % MOD;
            }
        }
    }

    cout << dp[N] << endl;

    return 0;
}
