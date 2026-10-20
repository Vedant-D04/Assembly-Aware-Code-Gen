#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> denominations(m);
    for (int i = 0; i < m; ++i) {
        cin >> denominations[i];
    }

    // Initialize the dp array with a large number
    vector<int> dp(n + 1, n + 1);
    dp[0] = 0; // Base case: 0 coins needed to make change for 0 cents

    // Fill the dp array
    for (int i = 1; i <= n; ++i) {
        for (int coin : denominations) {
            if (i - coin >= 0) {
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }

    // Output the result
    cout << dp[n] << endl;

    return 0;
}
