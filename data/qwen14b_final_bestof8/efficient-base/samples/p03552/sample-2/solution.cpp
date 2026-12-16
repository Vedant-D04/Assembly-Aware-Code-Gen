#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Z, W;
    cin >> N >> Z >> W;

    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    // dp[i][j] = max score if player j starts with i cards remaining
    // j = 0 for X, j = 1 for Y
    vector<vector<int>> dp(N + 1, vector<int>(2, 0));

    for (int i = N - 1; i >= 0; --i) {
        for (int j = 0; j < 2; ++j) {
            int &res = dp[i][j];
            res = -1e9;
            for (int k = 1; k <= N - i; ++k) {
                int next_player = (j + 1) % 2;
                int new_card = a[i + k - 1];
                if (j == 0) {
                    // X's turn, maximize the score
                    res = max(res, abs(new_card - W) + dp[i + k][next_player]);
                } else {
                    // Y's turn, minimize the score
                    res = min(res, abs(new_card - Z) + dp[i + k][next_player]);
                }
            }
        }
    }

    cout << dp[0][0] << '\n';

    return 0;
}
