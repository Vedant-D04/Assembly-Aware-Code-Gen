#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    int black_count = 0;
    for (char c : S) {
        if (c == 'B') {
            black_count++;
        }
    }

    // If the number of black squares is odd, it's impossible to make all squares white
    if (black_count % 2 != 0) {
        cout << 0 << '\n';
        return 0;
    }

    // dp[i][j] will store the number of ways to process the first i squares with j black squares remaining
    vector<vector<int>> dp(2 * N + 1, vector<int>(black_count / 2 + 1, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= 2 * N; ++i) {
        for (int j = 0; j <= black_count / 2; ++j) {
            dp[i][j] = dp[i - 1][j];
            if (i > 1 && j > 0) {
                dp[i][j] = (dp[i][j] + dp[i - 2][j - 1]) % MOD;
            }
        }
    }

    cout << dp[2 * N][0] << '\n';
    return 0;
}
