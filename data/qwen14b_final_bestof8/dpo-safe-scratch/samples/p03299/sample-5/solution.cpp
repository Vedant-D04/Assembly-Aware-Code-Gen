#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    vector<int> h(N);
    for (int &x : h) cin >> x;

    // dp[i][j] will store the number of ways to paint the first i columns
    // such that the last column has j squares remaining.
    vector<vector<long long>> dp(N + 1, vector<long long>(1001, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j <= h[i - 1]; ++j) {
            for (int k = 0; k <= h[i - 2]; ++k) {
                if (min(j, k) >= 1) {
                    // There are exactly two red and two blue squares in the overlapping region.
                    dp[i][j] = (dp[i][j] + dp[i - 1][k]) % MOD;
                }
            }
        }
    }

    long long result = 0;
    for (int j = 1; j <= h[N - 1]; ++j) {
        result = (result + dp[N][j]) % MOD;
    }

    cout << result << endl;

    return 0;
}
