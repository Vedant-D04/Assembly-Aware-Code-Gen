#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N, T;
    cin >> N >> T;
    
    vector<int> difficulties(N);
    for (int i = 0; i < N; ++i) {
        cin >> difficulties[i];
    }
    
    // Sort the difficulties to make it easier to count valid sequences
    sort(difficulties.begin(), difficulties.end());
    
    // dp[i] will store the number of ways to arrange the first i+1 difficulties
    vector<long long> dp(N, 0);
    dp[0] = 1;
    
    // Iterate over each difficulty level
    for (int i = 1; i < N; ++i) {
        // For each previous difficulty level, check if it can be followed by the current one
        for (int j = 0; j <= i && difficulties[i] - difficulties[j] <= T; ++j) {
            dp[i] = (dp[i] + dp[j]) % MOD;
        }
    }
    
    // The answer is the sum of all ways to arrange the last N-1 difficulties
    long long result = 0;
    for (int i = N - T - 1; i < N; ++i) {
        result = (result + dp[i]) % MOD;
    }
    
    cout << result << endl;
    
    return 0;
}
