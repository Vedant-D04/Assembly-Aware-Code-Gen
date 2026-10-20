#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int N, M, X;
    cin >> N >> M >> X;
    
    vector<int> costs(N);
    vector<vector<int>> benefits(N, vector<int>(M));
    
    for (int i = 0; i < N; ++i) {
        cin >> costs[i];
        for (int j = 0; j < M; ++j) {
            cin >> benefits[i][j];
        }
    }
    
    const int MAX_MASK = 1 << N;
    vector<array<int, M>> dp(MAX_MASK, array<int, M>{0});
    vector<int> min_cost(MAX_MASK, INT_MAX);
    min_cost[0] = 0;
    
    for (int mask = 0; mask < MAX_MASK; ++mask) {
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                int new_mask = mask ^ (1 << i);
                int new_cost = min_cost[new_mask] + costs[i];
                bool valid = true;
                for (int j = 0; j < M; ++j) {
                    dp[mask][j] = dp[new_mask][j] + benefits[i][j];
                    if (dp[mask][j] < X) {
                        valid = false;
                    }
                }
                if (valid) {
                    min_cost[mask] = min(min_cost[mask], new_cost);
                }
            }
        }
    }
    
    int result = min_cost[(1 << N) - 1];
    if (result == INT_MAX) {
        cout << -1 << endl;
    } else {
        cout << result << endl;
    }
    
    return 0;
}
