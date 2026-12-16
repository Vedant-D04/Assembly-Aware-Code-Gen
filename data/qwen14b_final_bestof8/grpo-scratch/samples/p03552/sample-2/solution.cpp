#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, Z, W;
    cin >> N >> Z >> W;
    
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    // If there's only one card, the score is simply the absolute difference between Z and that card.
    if (N == 1) {
        cout << abs(a[0] - Z) << endl;
        return 0;
    }
    
    // If there's only two cards, X will take the first card and Y will take the second card.
    if (N == 2) {
        cout << abs(W - a[0]) << endl;
        return 0;
    }
    
    // Dynamic programming to solve the problem
    vector<vector<int>> dp(N + 1, vector<int>(N + 1, 0));
    
    // Base cases
    dp[N][0] = abs(W - a[N - 1]);
    dp[N - 1][1] = abs(Z - a[N - 2]);
    
    // Fill the DP table
    for (int i = N - 2; i >= 0; --i) {
        for (int j = 1; j <= N - i; ++j) {
            if (j % 2 == 1) { // X's turn
                dp[i][j] = max(abs(a[i + j - 1] - W) + dp[i + j][0], dp[i + 1][j - 1]);
            } else { // Y's turn
                dp[i][j] = min(abs(a[i + j - 1] - Z) + dp[i + j][1], dp[i + 1][j - 1]);
            }
        }
    }
    
    // The answer is the value when X starts with all cards
    cout << dp[0][N] << endl;
    
    return 0;
}
