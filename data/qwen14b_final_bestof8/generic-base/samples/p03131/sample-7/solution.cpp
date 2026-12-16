#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long K, A, B;
    cin >> K >> A >> B;

    // Initialize the dp array
    vector<long long> dp(K + 1);
    dp[0] = 0; // Initially, no biscuits and no operations

    for (long long i = 1; i <= K; ++i) {
        // Option 1: Perform a hit operation
        dp[i] = dp[i - 1] + 1;

        // Option 2: Exchange biscuits for yen and then back to biscuits
        if (i >= A) {
            dp[i] = max(dp[i], dp[i - A] * B);
        }

        // Option 3: Exchange biscuits for yen, perform hit, and then exchange back to biscuits
        if (i >= A + 1) {
            dp[i] = max(dp[i], (dp[i - A - 1] + 1) * B);
        }
    }

    cout << dp[K] << endl;
    return 0;
}
