#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, Z, W;
    cin >> N >> Z >> W;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    // If there's only one card, the score is the absolute difference between Z and that card
    if (N == 1) {
        cout << abs(Z - a[0]) << endl;
        return 0;
    }
    
    // If there are two cards, the score is the absolute difference between the last card and the second last card
    if (N == 2) {
        cout << abs(a[1] - a[0]) << endl;
        return 0;
    }
    
    // For N >= 3, we need to consider the optimal strategy
    // X will try to maximize the score, Y will try to minimize it
    // We can use dynamic programming to solve this problem
    
    // dp[i][j] represents the maximum score X can achieve if there are i cards left and it's player j's turn
    // j = 0 means it's X's turn, j = 1 means it's Y's turn
    vector<vector<int>> dp(N + 1, vector<int>(2, 0));
    
    // Base case: if there are 0 cards left, the score is 0
    for (int j = 0; j < 2; ++j) {
        dp[0][j] = 0;
    }
    
    // Fill the dp table
    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (j == 0) { // X's turn
                // X can draw 1 to i cards
                int max_score = 0;
                for (int k = 1; k <= i; ++k) {
                    int score = abs(a[N - i] - a[N - i + k - 1]) + dp[i - k][1];
                    max_score = max(max_score, score);
                }
                dp[i][j] = max_score;
            } else { // Y's turn
                // Y can draw 1 to i cards
                int min_score = INT_MAX;
                for (int k = 1; k <= i; ++k) {
                    int score = dp[i - k][0];
                    min_score = min(min_score, score);
                }
                dp[i][j] = min_score;
            }
        }
    }
    
    // The final answer is the maximum score X can achieve with N cards left and it's X's turn
    cout << dp[N][0] << endl;
    
    return 0;
}
