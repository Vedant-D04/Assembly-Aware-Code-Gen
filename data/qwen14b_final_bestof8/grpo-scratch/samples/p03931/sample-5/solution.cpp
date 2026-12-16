#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // Generate all subsets
    int total_subsets = 1 << n;
    long long count = 0;

    for (int mask = 0; mask < total_subsets; ++mask) {
        int xor_sum = 0;
        vector<int> subset;
        for (int j = 0; j < n; ++j) {
            if (mask & (1 << j)) {
                xor_sum ^= a[j];
                subset.push_back(a[j]);
            }
        }
        if (xor_sum == k && !subset.empty()) {
            // Calculate the number of permutations of the subset
            int m = subset.size();
            long long permutations = 1;
            for (int i = 1; i <= m; ++i) {
                permutations = (permutations * i) % MOD;
            }
            count = (count + permutations) % MOD;
        }
    }

    cout << count << endl;
    return 0;
}
