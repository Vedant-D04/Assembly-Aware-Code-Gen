#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

const int INF = INT_MAX;

int main() {
    int N;
    cin >> N;
    
    vector<vector<int>> C(N, vector<int>(N));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cin >> C[i][j];
        }
    }
    
    // Initialize the DP table
    vector<vector<int>> dp(1 << N, vector<int>(N, INF));
    
    // Base case: starting point
    for (int i = 0; i < N; ++i) {
        dp[1 << i][i] = 0;
    }
    
    // Fill the DP table
    for (int mask = 1; mask < (1 << N); ++mask) {
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                for (int j = 0; j < N; ++j) {
                    if (mask & (1 << j)) continue;
                    dp[mask | (1 << j)][j] = min(dp[mask | (1 << j)][j], dp[mask][i] + C[i][j]);
                }
            }
        }
    }
    
    // Find the minimum cost to visit all areas
    int min_cost = INF;
    for (int i = 0; i < N; ++i) {
        min_cost = min(min_cost, dp[(1 << N) - 1][i]);
    }
    
    cout << min_cost << endl;
    
    return 0;
}
