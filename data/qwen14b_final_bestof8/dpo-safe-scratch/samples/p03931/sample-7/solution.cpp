#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

const int MOD = 1e9 + 7;

// Function to calculate factorial modulo MOD
long long factorial(int n) {
    long long result = 1;
    for (int i = 2; i <= n; ++i) {
        result = (result * i) % MOD;
    }
    return result;
}

// Function to calculate the number of permutations of a subset
long long countPermutations(const vector<int>& subset) {
    int n = subset.size();
    return factorial(n);
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    long long totalWays = 0;

    // Generate all subsets using bitmasking
    for (int mask = 1; mask < (1 << n); ++mask) {
        vector<int> subset;
        int xorSum = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                subset.push_back(a[i]);
                xorSum ^= a[i];
            }
        }
        if (xorSum == k) {
            totalWays = (totalWays + countPermutations(subset)) % MOD;
        }
    }

    cout << totalWays << endl;
    return 0;
}
