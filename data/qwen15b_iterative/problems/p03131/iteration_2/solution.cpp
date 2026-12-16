#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    int K, A, B;
    cin >> K >> A >> B;

    // Calculate the maximum number of biscuits using dynamic programming
    vector<long long> dp(K + 1, 0);
    dp[0] = 1; // Start with one biscuit

    for (int i = 1; i <= K; ++i) {
        if (i % 2 == 0) {
            // Hit the pocket
            dp[i] = dp[i - 1] + 1;
        } else {
            // Exchange A biscuits to 1 yen
            dp[i] = max(dp[i], dp[i - A] + 1);
        }
    }

    // If there is any remaining yen, exchange it to B biscuits
    if (dp[K] % B != 0) {
        dp[K] += B - (dp[K] % B);
    }

    cout << dp[K] << endl;

    return 0;
}
