#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int C, N, M;
    cin >> C >> N >> M;

    vector<pair<int, int>> gifts(N);
    for (int i = 0; i < N; ++i) {
        cin >> gifts[i].first >> gifts[i].second;
    }

    // dp[k][j] will store the maximum price for k children with total size j
    vector<vector<int>> dp(M + 1, vector<int>(C + 1, 0));

    for (int k = 1; k <= M; ++k) {
        for (int i = 0; i < N; ++i) {
            int size = gifts[i].first;
            int price = gifts[i].second;
            for (int j = C; j >= size; --j) {
                dp[k][j] = max(dp[k][j], dp[k][j - size] + price);
            }
        }
        for (int j = 0; j <= C; ++j) {
            dp[k][j] = max(dp[k][j], dp[k - 1][j]);
        }
    }

    for (int k = 1; k <= M; ++k) {
        cout << dp[k][C] << "\n";
    }

    return 0;
}
