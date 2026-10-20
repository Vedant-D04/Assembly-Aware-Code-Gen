#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int T;
    cin >> T;
    
    while (T--) {
        int n;
        cin >> n;
        vector<int> cards(n);
        for (int i = 0; i < n; ++i) {
            cin >> cards[i];
        }
        
        // Dynamic programming table
        vector<vector<int>> dp(n, vector<int>(n, 0));
        vector<vector<int>> sum(n, vector<int>(n, 0));
        
        // Precompute the prefix sums
        for (int i = 0; i < n; ++i) {
            sum[i][i] = cards[i];
            for (int j = i + 1; j < n; ++j) {
                sum[i][j] = sum[i][j - 1] + cards[j];
            }
        }
        
        // Fill the DP table
        for (int length = 2; length <= n; ++length) {
            for (int i = 0; i <= n - length; ++i) {
                int j = i + length - 1;
                for (int k = i; k < j; ++k) {
                    dp[i][j] = max(dp[i][j], dp[i][k] + dp[k + 1][j] + sum[i][k] + sum[k + 1][j]);
                }
            }
        }
        
        cout << dp[0][n - 1] << endl;
    }
    
    return 0;
}
