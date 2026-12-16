#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    // Calculate the total number of subsets
    int total_subsets = (1 << n) - 1; // 2^n - 1

    // Use a map to count subsets with each possible XOR value
    map<int, int> xor_count;
    for (int mask = 1; mask <= total_subsets; ++mask) {
        int xor_val = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                xor_val ^= a[i];
            }
        }
        xor_count[xor_val]++;
    }

    // If there are no subsets with XOR value k, the answer is 0
    if (xor_count.find(k) == xor_count.end()) {
        cout << 0 << '\n';
        return 0;
    }

    // Calculate the number of permutations for each subset size
    long long result = 0;
    for (auto &p : xor_count) {
        if (p.first == k) {
            int size = __builtin_popcount(p.second); // Count the number of 1s in the bitmask
            long long permutations = 1;
            for (int i = 1; i <= size; ++i) {
                permutations = permutations * i % MOD;
            }
            result = (result + permutations) % MOD;
        }
    }

    cout << result << '\n';
    return 0;
}
