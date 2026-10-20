#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, Z, W;
    cin >> N >> Z >> W;
    
    vector<int> cards(N);
    for (int i = 0; i < N; ++i) {
        cin >> cards[i];
    }
    
    // If there's only one card, the score is simply the absolute difference between Z and W
    if (N == 1) {
        cout << abs(cards[0] - W) << endl;
        return 0;
    }
    
    // If there are two cards, X can choose to take either the first or the second card
    if (N == 2) {
        int score1 = abs(cards[0] - W);
        int score2 = abs(cards[1] - Z);
        cout << max(score1, score2) << endl;
        return 0;
    }
    
    // For more than two cards, we need to simulate the game
    // X will try to maximize the score, Y will try to minimize it
    
    // Initialize the dp table
    vector<vector<int>> dp(N + 1, vector<int>(2, 0));
    
    // Base cases
    dp[1][0] = abs(cards[0] - W);
    dp[1][1] = abs(cards[0] - Z);
    
    for (int i = 2; i <= N; ++i) {
        // X's turn
        dp[i][0] = max(dp[i-1][1], abs(cards[i-1] - W));
        
        // Y's turn
        dp[i][1] = min(dp[i-1][0], abs(cards[i-1] - Z));
    }
    
    // The final score is the maximum score X can achieve
    cout << dp[N][0] << endl;
    
    return 0;
}
