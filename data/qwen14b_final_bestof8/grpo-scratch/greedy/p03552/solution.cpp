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
    
    // If there's only one card, the score is simply the absolute difference between Z and W.
    if (N == 1) {
        cout << abs(cards[0] - W) << endl;
        return 0;
    }
    
    // If there are two cards, the score is the maximum of the absolute differences between Z and the second card,
    // and between W and the first card.
    if (N == 2) {
        cout << max(abs(cards[1] - W), abs(cards[0] - Z)) << endl;
        return 0;
    }
    
    // For more than two cards, we need to simulate the game.
    // We will use dynamic programming to keep track of the best possible scores.
    vector<vector<int>> dp(N + 1, vector<int>(2));
    
    // Base cases
    dp[0][0] = Z;
    dp[0][1] = W;
    
    for (int i = 1; i <= N; ++i) {
        // X's turn: maximize the score
        dp[i][0] = max(dp[i-1][1] - cards[i-1], dp[i-2][1] - cards[i-2]);
        
        // Y's turn: minimize the score
        dp[i][1] = min(dp[i-1][0] + cards[i-1], dp[i-2][0] + cards[i-2]);
    }
    
    // The final score is the absolute difference between the last card in X's hand and Y's hand.
    cout << abs(dp[N][0] - dp[N][1]) << endl;
    
    return 0;
}
