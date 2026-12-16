#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    long long result = 0;
    // Iterate over all possible subsets using bitmasking
    for (int mask = 0; mask < (1 << n); ++mask) {
        int xor_sum = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                xor_sum ^= a[i];
            }
        }
        if (xor_sum == k) {
            // Count permutations of the chosen subset
            int subset_size = __builtin_popcount(mask);
            result = (result + factorial[subset_size]) % MOD;
        }
    }

    cout << result << '\n';
    return 0;
}
