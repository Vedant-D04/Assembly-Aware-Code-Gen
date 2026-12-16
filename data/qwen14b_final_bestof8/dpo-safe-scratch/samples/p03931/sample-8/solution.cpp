#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int n, k;
    cin >> n >> k;
    
    vector<int> a(n);
    for (int &x : a) {
        cin >> x;
    }
    
    long long total_ways = 0;
    
    // Generate all subsets
    for (int mask = 1; mask < (1 << n); ++mask) {
        int xor_sum = 0;
        int subset_size = 0;
        
        // Compute XOR and size of the current subset
        for (int j = 0; j < n; ++j) {
            if (mask & (1 << j)) {
                xor_sum ^= a[j];
                subset_size++;
            }
        }
        
        // Check if the XOR of the subset equals k
        if (xor_sum == k) {
            // Calculate the number of permutations of the subset
            long long permutations = 1;
            for (int i = 1; i <= subset_size; ++i) {
                permutations = (permutations * i) % MOD;
            }
            total_ways = (total_ways + permutations) % MOD;
        }
    }
    
    cout << total_ways << endl;
    
    return 0;
}
