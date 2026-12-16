#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    // Count the number of black squares
    int black_count = 0;
    for (char c : S) {
        if (c == 'B') {
            black_count++;
        }
    }

    // If the number of black squares is odd, it's impossible to make all squares white
    if (black_count % 2 != 0) {
        cout << 0 << endl;
        return 0;
    }

    // Initialize dp table
    vector<vector<int>> dp(2 * N + 1, vector<int>(N + 1, 0));
    dp[0][0] = 1; // Base case: 1 way to have 0 black squares with 0 inversions

    // Fill the dp table
    for (int i = 1; i <= 2 * N; ++i) {
        for (int j = 0; j <= min(i / 2, N); ++j) {
            dp[i][j] = dp[i - 1][j];
            if (i >= 2 && j > 0) {
                dp[i][j] = (dp[i][j] + dp[i - 2][j - 1]) % MOD;
            }
        }
    }

    // The answer is the number of ways to make all squares white with exactly N/2 inversions
    cout << dp[2 * N][N / 2] << endl;

    return 0;
}
