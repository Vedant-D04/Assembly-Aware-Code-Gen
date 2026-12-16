#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

const int MOD = 1000000007;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // dp[mask] will store the number of ways to form a subsequence with XOR equal to mask
    vector<int> dp(1 << 8, 0);
    dp[0] = 1; // Base case: there's one way to have an empty subsequence with XOR 0

    for (int num : a) {
        vector<int> new_dp(dp);
        for (int mask = 0; mask < (1 << 8); ++mask) {
            new_dp[mask ^ num] = (new_dp[mask ^ num] + dp[mask]) % MOD;
        }
        dp = move(new_dp);
    }

    cout << dp[k] << endl;
    return 0;
}
