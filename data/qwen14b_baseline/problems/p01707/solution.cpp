#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1000000007;

int main() {
    long long N, D, X;
    while (cin >> N >> D >> X) {
        if (N == 0 && D == 0 && X == 0) break;
        
        if (N >= X || D == 1) {
            cout << 0 << endl;
            continue;
        }
        
        vector<vector<int>> dp(D + 1, vector<int>(N + 1, 0));
        dp[0][0] = 1;
        
        for (int d = 1; d <= D; ++d) {
            for (int n = 0; n <= N; ++n) {
                for (int i = 1; i < X; ++i) {
                    if (n - i >= 0) {
                        dp[d][n] = (dp[d][n] + dp[d - 1][n - i]) % MOD;
                    }
                }
            }
        }
        
        cout << dp[D][N] << endl;
    }
    return 0;
}
