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
        cout << abs(cards[0] - Z) << endl;
        return 0;
    }

    // Calculate the maximum possible score X can achieve.
    int max_score = 0;

    // If X takes the first card, Y will take the rest.
    max_score = max(max_score, abs(cards[0] - W));

    // If X takes the last card, Y will take the rest.
    max_score = max(max_score, abs(cards.back() - Z));

    // If X takes any other set of cards, we need to consider the optimal strategy for both players.
    // We use dynamic programming to find the optimal strategy.
    vector<vector<int>> dp(N, vector<int>(2));

    // Base cases
    dp[0][0] = cards[0]; // X takes the first card
    dp[0][1] = Z;         // Y takes the first card

    dp[N-1][0] = cards.back(); // X takes the last card
    dp[N-1][1] = W;           // Y takes the last card

    // Fill the DP table
    for (int i = 1; i < N; ++i) {
        dp[i][0] = max(cards[i], dp[i-1][1]); // X takes the i-th card
        dp[i][1] = min(dp[i-1][0], Z);       // Y takes the i-th card
    }

    for (int i = N-2; i >= 0; --i) {
        dp[i][0] = max(dp[i+1][1], cards[i]); // X takes the i-th card
        dp[i][1] = min(dp[i+1][0], W);       // Y takes the i-th card
    }

    // Calculate the maximum score considering all possible splits
    for (int i = 0; i < N-1; ++i) {
        max_score = max(max_score, abs(dp[i][0] - dp[i+1][1]));
    }

    cout << max_score << endl;
    return 0;
}
