#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

// Function to compute factorial modulo MOD
vector<long long> factorial(int n) {
    vector<long long> fact(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }
    return fact;
}

// Function to compute modular inverse using Fermat's Little Theorem
long long modInverse(long long a, int p) {
    return power(a, p - 2, p);
}

// Function to compute power modulo p
long long power(long long a, int p, int m) {
    long long res = 1;
    while (p > 0) {
        if (p & 1)
            res = res * a % m;
        a = a * a % m;
        p >>= 1;
    }
    return res;
}

// Function to compute nCr % MOD
long long nCr(int n, int r, const vector<long long>& fact) {
    if (r > n) return 0;
    long long res = fact[n];
    res = res * modInverse(fact[r], MOD) % MOD;
    res = res * modInverse(fact[n - r], MOD) % MOD;
    return res;
}

int main() {
    string S;
    long long K;
    cin >> S >> K;

    int zeros = 0, ones = 0;
    for (char c : S) {
        if (c == '0') zeros++;
        else ones++;
    }

    // Calculate the total number of possible swaps
    long long totalSwaps = (long long)zeros * ones;

    // If K >= totalSwaps, we can perform all possible swaps
    if (K >= totalSwaps) {
        cout << (totalSwaps % MOD + 1) % MOD << endl;
        return 0;
    }

    // Calculate the number of distinct strings using combinatorics
    vector<long long> fact = factorial(zeros + ones);
    long long result = 1;
    for (int i = 0; i <= K; ++i) {
        result = (result + nCr(totalSwaps, i, fact)) % MOD;
    }

    cout << result << endl;
    return 0;
}
