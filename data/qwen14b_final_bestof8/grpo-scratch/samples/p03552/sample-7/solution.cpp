#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    int N, Z, W;
    cin >> N >> Z >> W;
    
    vector<int> deck(N);
    for (int i = 0; i < N; ++i) {
        cin >> deck[i];
    }
    
    // dp[i][j] represents the maximum score X can achieve if there are i cards left and it's player j's turn.
    vector<vector<int>> dp(N + 1, vector<int>(2, -1));
    
    // Base case: if there are no cards left, the score is 0.
    dp[0][0] = 0;
    dp[0][1] = 0;
    
    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j < 2; ++j) {
            int &current = dp[i][j];
            int opponent = (j == 0) ? 1 : 0;
            
            // Try drawing k cards (1 <= k <= i)
            for (int k = 1; k <= i; ++k) {
                int new_card = deck[i - k];
                int new_score = abs(new_card - (j == 0 ? W : Z));
                
                if (j == 0) {
                    // Player X's turn: maximize the score
                    current = max(current, new_score - dp[i - k][opponent]);
                } else {
                    // Player Y's turn: minimize the score
                    current = min(current, new_score - dp[i - k][opponent]);
                }
            }
        }
    }
    
    // The final result is the maximum score X can achieve with N cards and it being their turn.
    cout << dp[N][0] << endl;
    
    return 0;
}
