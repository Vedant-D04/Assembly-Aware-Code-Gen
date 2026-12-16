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

    // dp[i][j] will store the maximum score X can achieve starting from the i-th card
    // with X having card value j and Y having card value k.
    vector<vector<int>> dp(N + 1, vector<int>(N + 1, 0));

    // Base case: if there are no more cards, the score is the absolute difference between X's and Y's cards.
    for (int j = 0; j <= N; ++j) {
        dp[N][j] = abs(cards.back() - j);
    }

    // Fill the dp table from bottom to top
    for (int i = N - 1; i >= 0; --i) {
        for (int j = 0; j <= N; ++j) {
            int max_score = 0;
            for (int k = 1; k <= N - i; ++k) {
                int next_card = cards[i + k - 1];
                if (i + k == N) {
                    max_score = max(max_score, abs(next_card - j));
                } else {
                    max_score = max(max_score, min(dp[i + k + 1][next_card], abs(next_card - j)));
                }
            }
            dp[i][j] = max_score;
        }
    }

    // The initial state is when X has card Z and Y has card W, and there are N cards in the deck.
    cout << dp[0][Z] << endl;
    return 0;
}
