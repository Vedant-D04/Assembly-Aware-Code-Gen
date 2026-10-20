#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

// Function to calculate factorial modulo MOD
vector<long long> fact(int n) {
    vector<long long> f(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        f[i] = f[i - 1] * i % MOD;
    }
    return f;
}

// Function to calculate modular inverse using Fermat's little theorem
long long modInverse(long long a, long long m) {
    return pow(a, m - 2, m);
}

// Function to calculate nCr modulo MOD
long long nCr(vector<long long>& fact, int n, int r) {
    if (r > n) return 0;
    return fact[n] * modInverse(fact[r], MOD) % MOD * modInverse(fact[n - r], MOD) % MOD;
}

// Function to count the number of valid sequences
long long countSequences(int N, int M, int L, int R) {
    vector<long long> fact = fact(N + 10);
    long long result = 0;

    // Iterate over possible values for the M-th and (M+1)-th elements
    for (int x = 0; x <= R; ++x) {
        // Calculate the sum of the remaining N-M elements
        int remainingSum = L - M * x;
        if (remainingSum < 0) continue;
        int maxRemaining = R - M * x;

        // Count the number of ways to distribute the remaining sum
        for (int y = 0; y <= maxRemaining; ++y) {
            int totalSum = M * x + y;
            if (totalSum < L || totalSum > R) continue;
            int remainingElements = N - M;
            long long ways = nCr(fact, remainingElements + y, y);
            result = (result + ways) % MOD;
        }
    }

    return result;
}

int main() {
    int N, M, L, R;
    cin >> N >> M >> L >> R;
    cout << countSequences(N, M, L, R) << endl;
    return 0;
}
