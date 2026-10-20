#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<long long> A(N-1);
    for(int i = 0; i < N-1; ++i) {
        cin >> A[i];
    }
    
    vector<vector<long long>> B(N, vector<long long>(M));
    for(int i = 0; i < N; ++i) {
        for(int j = 0; j < M; ++j) {
            cin >> B[i][j];
        }
    }
    
    // Initialize DP table
    vector<vector<long long>> dp(N, vector<long long>(1 << M, LLONG_MIN));
    
    // Base case: starting from each restaurant with no tickets used
    for(int i = 0; i < N; ++i) {
        dp[i][0] = 0;
    }
    
    // Fill the DP table
    for(int i = 0; i < N; ++i) {
        for(int mask = 0; mask < (1 << M); ++mask) {
            if(dp[i][mask] == LLONG_MIN) continue;
            for(int j = 0; j < M; ++j) {
                if(mask & (1 << j)) continue;
                int new_mask = mask | (1 << j);
                for(int k = 0; k < N; ++k) {
                    if(k == i) continue;
                    long long cost = A[abs(i - k)];
                    dp[k][new_mask] = max(dp[k][new_mask], dp[i][mask] + B[k][j] - cost);
                }
            }
        }
    }
    
    // Find the maximum happiness
    long long max_happiness = LLONG_MIN;
    for(int i = 0; i < N; ++i) {
        max_happiness = max(max_happiness, dp[i][(1 << M) - 1]);
    }
    
    cout << max_happiness << endl;
    
    return 0;
}
