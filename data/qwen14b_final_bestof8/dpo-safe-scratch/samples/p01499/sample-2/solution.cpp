#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, T;
    cin >> N >> T;

    vector<int> D(N);
    for (int i = 0; i < N; ++i) {
        cin >> D[i];
    }

    // dp[i][j] means the number of ways to play the first i stages ending with stage j
    vector<vector<long long>> dp(N, vector<long long>(N, 0));
    dp[0][0] = 1;

    for (int i = 1; i < N; ++i) {
        for (int j = 0; j <= i; ++j) {
            if (D[j] <= D[i] && D[i] - D[j] <= T) {
                for (int k = 0; k <= j; ++k) {
                    dp[i][j] = (dp[i][j] + dp[i-1][k]) % MOD;
                }
            }
        }
    }

    long long result = 0;
    for (int j = 0; j < N; ++j) {
        result = (result + dp[N-1][j]) % MOD;
    }

    cout << result << endl;

    return 0;
}
