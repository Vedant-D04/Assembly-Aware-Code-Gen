#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

int main() {
    int N, T;
    cin >> N >> T;
    
    vector<int> D(N);
    for (int i = 0; i < N; ++i) {
        cin >> D[i];
    }
    
    // Sort the difficulties
    sort(D.begin(), D.end());
    
    // dp[i] will store the number of ways to play the first i stages
    vector<long long> dp(N + 1, 0);
    dp[0] = 1; // There's one way to play zero stages (do nothing)
    
    for (int i = 1; i <= N; ++i) {
        for (int j = max(0, i - T); j < i; ++j) {
            if (D[j] < D[i]) {
                dp[i] = (dp[i] + dp[j]) % MOD;
            }
        }
    }
    
    cout << dp[N] << endl;
    
    return 0;
}
