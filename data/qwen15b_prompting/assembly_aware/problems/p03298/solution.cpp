#include <iostream>
#include <vector>

using namespace std;

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    vector<vector<int>> dp(1 << (2 * N), vector<int>(2, 0));

    // Base case: when N = 0, there's only one way to paint the string
    if (N == 0) {
        dp[0][0] = 1; // All characters are blue
        dp[0][1] = 1; // All characters are red
        return 0;
    }

    // Fill the DP table
    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < 2; ++k) {
                if (S[i - 1] == 'a' + j && S[N + i - 1] == 'a' + k) {
                    dp[(1 << i)][j] += dp[(1 << (i - 1))][k];
                }
            }
        }
    }

    cout << dp[(1 << N)][0] << endl;
    return 0;
}
