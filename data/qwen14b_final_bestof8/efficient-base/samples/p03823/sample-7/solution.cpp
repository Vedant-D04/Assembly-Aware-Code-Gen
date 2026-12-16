#include <cstdio>
#include <vector>

const int MOD = 1e9 + 7;

int main() {
    long long N, A, B;
    scanf("%lld %lld %lld", &N, &A, &B);
    
    std::vector<long long> S(N);
    for(long long i = 0; i < N; ++i) {
        scanf("%lld", &S[i]);
    }
    
    // dp[i] will store the number of ways to partition the first i elements
    std::vector<int> dp(N + 1, 0);
    dp[0] = 1; // Base case: one way to partition zero elements (both sets are empty)
    
    for(long long i = 1; i <= N; ++i) {
        dp[i] = (2 * dp[i - 1]) % MOD; // Initially, we can either include S[i-1] in X or Y
        
        // Check if we can include S[i-1] in X
        if(i >= 2 && S[i - 1] - S[i - 2] >= A) {
            dp[i] = (dp[i] + dp[i - 2]) % MOD;
        }
        
        // Check if we can include S[i-1] in Y
        if(i >= 2 && S[i - 1] - S[i - 2] >= B) {
            dp[i] = (dp[i] + dp[i - 2]) % MOD;
        }
    }
    
    printf("%d\n", dp[N]);
    return 0;
}
