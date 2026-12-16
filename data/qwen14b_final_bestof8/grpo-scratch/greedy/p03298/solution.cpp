#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

typedef long long ll;

ll dp[19][19][1 << 18];

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    // Initialize dp array
    for (int i = 0; i <= N; ++i) {
        for (int j = 0; j <= N; ++j) {
            for (int mask = 0; mask < (1 << N); ++mask) {
                dp[i][j][mask] = 0;
            }
        }
    }

    // Base case: when both pointers meet in the middle
    dp[0][0][0] = 1;

    // Fill the dp table
    for (int i = 0; i <= N; ++i) {
        for (int j = 0; j <= N; ++j) {
            for (int mask = 0; mask < (1 << N); ++mask) {
                if (dp[i][j][mask] == 0) continue;

                // If we are at the end of the first half
                if (i == N) {
                    dp[i][j + 1][mask | (1 << j)] += dp[i][j][mask];
                }
                // If we are at the end of the second half
                else if (j == N) {
                    dp[i + 1][j][mask | (1 << i)] += dp[i][j][mask];
                }
                // If we are in the middle
                else {
                    if (S[i] == S[2 * N - 1 - j]) {
                        dp[i + 1][j][mask] += dp[i][j][mask];
                        dp[i][j + 1][mask | (1 << j)] += dp[i][j][mask];
                    }
                }
            }
        }
    }

    // Sum up all valid configurations
    ll result = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        result += dp[N][N][mask];
    }

    cout << result << endl;

    return 0;
}
