#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    long long N, A, B;
    cin >> N >> A >> B;
    
    vector<long long> S(N);
    for (long long &s : S) {
        cin >> s;
    }
    
    // Initialize DP table
    vector<vector<int>> dp(N + 1, vector<int>(2, 0));
    dp[0][0] = 1; // Base case: one way to partition an empty set
    
    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j < 2; ++j) {
            dp[i][j] = dp[i - 1][j]; // Not including S[i-1]
            
            if (j == 0 || (i > 1 && S[i - 1] - S[i - 2] >= A)) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j ^ 1]) % MOD; // Including S[i-1]
            }
        }
    }
    
    cout << (dp[N][0] + dp[N][1]) % MOD << endl;
    
    return 0;
}
