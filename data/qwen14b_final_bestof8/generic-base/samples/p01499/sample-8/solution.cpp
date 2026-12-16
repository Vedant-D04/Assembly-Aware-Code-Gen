#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, T;
    cin >> N >> T;

    vector<int> D(N);
    for (int i = 0; i < N; ++i) {
        cin >> D[i];
    }

    vector<long long> dp(N + 1);
    dp[0] = 1;

    for (int i = 0; i < N; ++i) {
        vector<long long> new_dp(N + 1);
        for (int j = 0; j <= T; ++j) {
            if (i > 0 && D[i] > D[i - 1]) {
                new_dp[j] = (new_dp[j] + dp[j]) % MOD;
            }
            if (j > 0) {
                new_dp[j] = (new_dp[j] + new_dp[j - 1]) % MOD;
            }
        }
        dp = move(new_dp);
    }

    long long result = 0;
    for (int j = 0; j <= T; ++j) {
        result = (result + dp[j]) % MOD;
    }

    cout << result << '\n';

    return 0;
}
