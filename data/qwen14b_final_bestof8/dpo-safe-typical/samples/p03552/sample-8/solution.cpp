#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int main() {
    int N, Z, W;
    cin >> N >> Z >> W;
    
    vector<int> a(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> a[i];
    }
    
    if (N == 1) {
        cout << abs(Z - W) << endl;
        return 0;
    }
    
    vector<vector<int>> dp(N + 1, vector<int>(N + 1));
    
    for (int i = N; i >= 1; --i) {
        for (int j = i; j <= N; ++j) {
            if ((j - i + 1) & 1) { // X's turn
                dp[i][j] = max(dp[i + 1][j], abs(a[j] - W));
                for (int k = i + 1; k < j; ++k) {
                    dp[i][j] = max(dp[i][j], dp[i + 1][k] + abs(a[k] - W));
                }
            } else { // Y's turn
                dp[i][j] = min(dp[i + 1][j], abs(a[j] - Z));
                for (int k = i + 1; k < j; ++k) {
                    dp[i][j] = min(dp[i][j], dp[i + 1][k] + abs(a[k] - Z));
                }
            }
        }
    }
    
    cout << dp[1][N] << endl;
    return 0;
}
