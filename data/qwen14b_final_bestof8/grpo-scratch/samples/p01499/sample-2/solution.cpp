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

    // Sort the difficulties to facilitate the counting process
    sort(D.begin(), D.end());

    // dp[i][j] will store the number of ways to arrange the first i+1 stages
    // such that the last stage has difficulty j
    vector<vector<int>> dp(N, vector<int>(100001, 0));

    // Base case: There's one way to arrange the first stage
    for (int j = 1; j <= D[0]; ++j) {
        dp[0][j] = 1;
    }

    // Fill the dp table
    for (int i = 1; i < N; ++i) {
        vector<int> prefix_sum(100001, 0);
        for (int j = 1; j <= 100000; ++j) {
            prefix_sum[j] = (prefix_sum[j - 1] + dp[i - 1][j]) % MOD;
        }

        for (int j = 1; j <= D[i]; ++j) {
            if (j > T) {
                dp[i][j] = prefix_sum[j - T];
            } else {
                dp[i][j] = prefix_sum[100000];
            }
        }
    }

    // Sum up all the ways to end with any difficulty level
    int result = 0;
    for (int j = 1; j <= 100000; ++j) {
        result = (result + dp[N - 1][j]) % MOD;
    }

    cout << result << endl;

    return 0;
}
