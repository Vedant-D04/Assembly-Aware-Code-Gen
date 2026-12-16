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
    
    // If there's only one card, the game ends immediately.
    if (N == 1) {
        cout << abs(cards[0] - W) << endl;
        return 0;
    }
    
    // Initialize the dp table
    vector<vector<int>> dp(N + 1, vector<int>(2));
    
    // Base case: When there are no cards left, the score is 0.
    for (int i = 0; i <= N; ++i) {
        dp[i][0] = 0;
        dp[i][1] = 0;
    }
    
    // Fill the dp table
    for (int i = N - 1; i >= 0; --i) {
        for (int turn = 0; turn < 2; ++turn) {
            if (turn == 0) { // X's turn to maximize the score
                dp[i][turn] = max(dp[i + 1][1], cards[i] - dp[i + 1][1]);
            } else { // Y's turn to minimize the score
                dp[i][turn] = min(dp[i + 1][0], dp[i + 1][0] - cards[i]);
            }
        }
    }
    
    // The initial score is the result of the first move by X
    int result = dp[0][0];
    
    cout << result << endl;
    
    return 0;
}
