#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

const int MOD = 1'000'000'007;

// Function to calculate factorial modulo MOD
long long factorial(int n) {
    long long result = 1;
    for (int i = 2; i <= n; ++i) {
        result = (result * i) % MOD;
    }
    return result;
}

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    // To store the number of valid subsets
    long long total_ways = 0;

    // Iterate over all possible subsets
    for (int mask = 0; mask < (1 << n); ++mask) {
        int xor_result = 0;
        std::vector<int> subset;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                xor_result ^= a[i];
                subset.push_back(a[i]);
            }
        }
        if (xor_result == k) {
            // Calculate the number of permutations of the subset
            long long permutations = factorial(subset.size());
            total_ways = (total_ways + permutations) % MOD;
        }
    }

    std::cout << total_ways << std::endl;
    return 0;
}
