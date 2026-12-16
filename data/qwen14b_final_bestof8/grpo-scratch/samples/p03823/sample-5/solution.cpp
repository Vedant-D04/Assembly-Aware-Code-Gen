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
    
    // Precompute the prefix sums for the number of valid partitions
    vector<long long> dp(N + 1, 0);
    dp[0] = 1; // Base case: one way to partition an empty set
    
    for (int i = 0; i < N; ++i) {
        vector<long long> new_dp(N + 1, 0);
        for (int j = 0; j <= i; ++j) {
            if (j == 0 || S[i] - S[j - 1] >= A) {
                new_dp[j + 1] = (new_dp[j + 1] + dp[j]) % MOD;
            }
            if (S[i] - S[j] >= B) {
                new_dp[j] = (new_dp[j] + dp[j]) % MOD;
            }
        }
        dp = move(new_dp);
    }
    
    cout << dp[N] << endl;
    return 0;
}
