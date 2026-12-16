#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N, T;
    cin >> N >> T;

    vector<int> difficulties(N);
    for (int i = 0; i < N; ++i) {
        cin >> difficulties[i];
    }

    sort(difficulties.begin(), difficulties.end());

    vector<vector<long long>> dp(N + 1, vector<long long>(T + 2, 0));
    dp[0][T + 1] = 1;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= T; ++j) {
            for (int k = 0; k <= T; ++k) {
                if (j + k <= T && difficulties[i] >= difficulties[i - j]) {
                    dp[i + 1][j + k] = (dp[i + 1][j + k] + dp[i][j]) % MOD;
                }
            }
        }
    }

    long long result = 0;
    for (int j = 0; j <= T; ++j) {
        result = (result + dp[N][j]) % MOD;
    }

    cout << result << endl;

    return 0;
}
