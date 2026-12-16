#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    long long N, A, B;
    cin >> N >> A >> B;

    vector<long long> S(N);
    for (long long &s : S) {
        cin >> s;
    }

    // Dynamic programming arrays
    vector<int> dp(N + 1, 0);
    vector<int> dp_prev(N + 1, 0);

    // Base case: one way to partition an empty set
    dp[0] = 1;

    for (int i = 0; i < N; ++i) {
        // Reset current dp array
        fill(dp.begin(), dp.end(), 0);

        // Iterate over possible sizes of subset X
        for (int j = 0; j <= i; ++j) {
            // If we add S[i] to X, check if it satisfies the condition
            if (j == 0 || S[i] - S[i - j] >= A) {
                dp[j + 1] = (dp[j + 1] + dp_prev[j]) % MOD;
            }
            // If we add S[i] to Y, check if it satisfies the condition
            if (i - j > 0 && S[i] - S[i - j - 1] >= B) {
                dp[j] = (dp[j] + dp_prev[j]) % MOD;
            }
        }

        // Swap dp and dp_prev for next iteration
        swap(dp, dp_prev);
    }

    // Sum up all valid partitions
    int result = 0;
    for (int j = 0; j <= N; ++j) {
        result = (result + dp_prev[j]) % MOD;
    }

    cout << result << endl;

    return 0;
}
