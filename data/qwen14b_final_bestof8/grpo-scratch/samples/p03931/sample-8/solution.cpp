#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1'000'000'007;

int main() {
    int n, k;
    cin >> n >> k;
    
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    
    // dp[mask] will store the XOR of the elements included in the subsequence represented by mask
    vector<int> dp(1 << n, 0);
    vector<long long> count(1 << n, 0);
    count[0] = 1; // There's one way to have an empty subsequence with XOR 0
    
    for (int i = 0; i < n; ++i) {
        for (int mask = (1 << n) - 1; mask >= 0; --mask) {
            if (mask & (1 << i)) {
                int new_mask = mask ^ (1 << i);
                dp[mask] = (dp[new_mask] ^ a[i]) % MOD;
                if (dp[mask] == k) {
                    count[mask] = (count[mask] + count[new_mask]) % MOD;
                }
            }
        }
    }
    
    long long result = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (dp[mask] == k) {
            result = (result + count[mask]) % MOD;
        }
    }
    
    cout << result << endl;
    
    return 0;
}
