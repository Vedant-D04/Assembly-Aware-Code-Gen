#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1'000'000'007;

int main() {
    int N, T;
    cin >> N >> T;
    
    vector<int> D(N);
    for (int i = 0; i < N; ++i) {
        cin >> D[i];
    }
    
    // Sort the difficulties
    sort(D.begin(), D.end());
    
    // dp[i] will store the number of ways to play the first i+1 stages
    vector<long long> dp(N, 0);
    dp[0] = 1;
    
    for (int i = 1; i < N; ++i) {
        dp[i] = dp[i - 1];
        if (D[i] <= D[i - 1] + T) {
            dp[i] = (dp[i] + dp[i - 1]) % MOD;
        }
        for (int j = i - 2; j >= 0 && D[i] <= D[j] + T; --j) {
            dp[i] = (dp[i] + dp[j]) % MOD;
        }
    }
    
    cout << dp[N - 1] << endl;
    
    return 0;
}
