#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 998244353;

int main() {
    string S;
    long long K;
    cin >> S >> K;
    
    int n = S.size();
    vector<int> zeros(n + 1), ones(n + 1);
    
    // Count the number of zeros and ones up to each position
    for (int i = 0; i < n; ++i) {
        zeros[i + 1] = zeros[i] + (S[i] == '0');
        ones[i + 1] = ones[i] + (S[i] == '1');
    }
    
    // Calculate the number of valid operations
    long long valid_ops = 0;
    for (int i = 0; i < n; ++i) {
        if (S[i] == '0') {
            valid_ops += ones[i];
        }
    }
    
    // If K is large enough, all possible permutations are reachable
    if (K >= valid_ops) {
        cout << (1LL * (zeros[n] + ones[n]) % MOD * (zeros[n] + ones[n] - 1) / 2 % MOD) << endl;
        return 0;
    }
    
    // Use dynamic programming to count the number of reachable states
    vector<vector<int>> dp(K + 1, vector<int>(n + 1));
    dp[0][zeros[n]] = 1;
    
    for (long long k = 0; k < K; ++k) {
        for (int z = 0; z <= n; ++z) {
            if (dp[k][z] == 0) continue;
            if (z > 0) dp[k + 1][z - 1] = (dp[k + 1][z - 1] + dp[k][z]) % MOD;
            if (z < n) dp[k + 1][z + 1] = (dp[k + 1][z + 1] + dp[k][z]) % MOD;
        }
    }
    
    // Sum up all reachable states
    int result = 0;
    for (int z = 0; z <= n; ++z) {
        result = (result + dp[K][z]) % MOD;
    }
    
    cout << result << endl;
    return 0;
}
