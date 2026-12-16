#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    // Sort the array to use subset generation
    sort(a.begin(), a.end());

    // dp[mask] will store the number of ways to form a subsequence with XOR k
    vector<int> dp(1 << n);
    dp[0] = 1; // Base case: empty subsequence

    // Iterate over all possible masks
    for (int mask = 1; mask < (1 << n); ++mask) {
        int xor_val = 0;
        int count = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                xor_val ^= a[i];
                ++count;
            }
        }
        if (xor_val == k) {
            dp[mask] = 1;
            // Calculate the number of permutations of this subset
            int perm = 1;
            for (int i = 1; i <= count; ++i) {
                perm = (1LL * perm * i) % MOD;
            }
            dp[mask] = perm;
        }
    }

    // Sum up all valid subsequences
    int result = 0;
    for (int i = 1; i < (1 << n); ++i) {
        result = (result + dp[i]) % MOD;
    }

    cout << result << endl;
    return 0;
}
