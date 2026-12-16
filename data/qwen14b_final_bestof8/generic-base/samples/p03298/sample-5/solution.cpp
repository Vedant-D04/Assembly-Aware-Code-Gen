#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    const int MAX_N = 18;
    vector<vector<int>> dp(2 * MAX_N + 1, vector<int>(1 << (2 * MAX_N), 0));
    dp[0][0] = 1;

    for (int i = 0; i < 2 * N; ++i) {
        for (int mask = 0; mask < (1 << (2 * N)); ++mask) {
            if (dp[i][mask] == 0) continue;
            if ((mask & (1 << i)) == 0) {
                dp[i + 1][mask | (1 << i)] += dp[i][mask];
            }
            if ((mask & (1 << (2 * N - 1 - i))) == 0) {
                dp[i + 1][mask | (1 << (2 * N - 1 - i))] += dp[i][mask];
            }
        }
    }

    int result = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        bool valid = true;
        for (int j = 0; j < N; ++j) {
            if (S[j] != S[2 * N - 1 - j]) continue;
            if (((mask >> j) & 1) != (((mask >> (2 * N - 1 - j)) & 1))) {
                valid = false;
                break;
            }
        }
        if (valid) {
            result += dp[2 * N][(1 << (2 * N)) - 1] / (1 << (2 * N));
        }
    }

    cout << result << endl;
    return 0;
}
