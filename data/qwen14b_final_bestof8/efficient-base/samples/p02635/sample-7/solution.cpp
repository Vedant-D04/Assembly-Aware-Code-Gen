#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 998244353;

// Function to multiply two numbers under modulo MOD
long long mod_mul(long long a, long long b) {
    return (a * b) % MOD;
}

// Function to add two numbers under modulo MOD
long long mod_add(long long a, long long b) {
    return (a + b) % MOD;
}

// Function to compute nCr % MOD using dynamic programming
vector<vector<long long>> compute_nCr(int n) {
    vector<vector<long long>> nCr(n + 1, vector<long long>(n + 1, 0));
    for (int i = 0; i <= n; ++i) {
        nCr[i][0] = nCr[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            nCr[i][j] = mod_add(nCr[i - 1][j], nCr[i - 1][j - 1]);
        }
    }
    return nCr;
}

// Function to compute the number of valid strings
int count_valid_strings(const string &s, long long k) {
    int n = s.size();
    int zeros = 0, ones = 0;
    
    // Count the number of 0s and 1s in the string
    for (char c : s) {
        if (c == '0') zeros++;
        else ones++;
    }
    
    // If there are no 0s or no 1s, the answer is 1 (only the original string)
    if (zeros == 0 || ones == 0) return 1;
    
    // Compute nCr table
    auto nCr = compute_nCr(n);
    
    // Calculate the number of ways to choose positions for 0s and 1s
    long long total_ways = 1;
    for (int i = 1; i <= zeros; ++i) {
        total_ways = mod_mul(total_ways, nCr[n - i + 1][i]);
    }
    
    // Calculate the number of valid strings after at most k operations
    long long result = 1;
    for (int i = 0; i <= min(k, zeros * ones); ++i) {
        result = mod_add(result, mod_mul(total_ways, nCr[zeros][i]));
    }
    
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string s;
    long long k;
    cin >> s >> k;
    
    cout << count_valid_strings(s, k) << '\n';
    
    return 0;
}
