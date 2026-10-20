#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    while (cin >> n && n != 0) {
        vector<int> weights(n);
        for (int i = 0; i < n; ++i) {
            cin >> weights[i];
        }

        vector<int> dp(n + 1, 0);

        for (int i = 1; i <= n; ++i) {
            if (i >= 2 && abs(weights[i - 1] - weights[i - 2]) <= 1) {
                dp[i] = max(dp[i], dp[i - 2] + 2);
            }
            if (i >= 3 && abs(weights[i - 1] - weights[i - 3]) <= 1) {
                dp[i] = max(dp[i], dp[i - 3] + 2);
            }
        }

        cout << dp[n] << endl;
    }
    return 0;
}
