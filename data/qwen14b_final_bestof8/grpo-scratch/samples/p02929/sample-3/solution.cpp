#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    string S;
    cin >> N >> S;

    // Count the number of black squares
    int black_count = 0;
    for (char c : S) {
        if (c == 'B') {
            black_count++;
        }
    }

    // If the number of black squares is not even, it's impossible to make all squares white
    if (black_count % 2 != 0) {
        cout << 0 << endl;
        return 0;
    }

    // Calculate the number of ways to choose pairs of squares
    long long result = 1;
    for (int i = 0; i < N; ++i) {
        result = (result * (2 * N - 2 * i)) % MOD;
        result = (result * modInverse(2 * i + 1, MOD)) % MOD;
    }

    cout << result << endl;
    return 0;
}

// Function to compute modular inverse using Fermat's Little Theorem
long long modInverse(long long a, long long m) {
    return power(a, m - 2, m);
}

// Function to compute power with modulo
long long power(long long x, long long y, long long p) {
    long long res = 1; // Initialize result
    x = x % p; // Update x if it is more than or equal to p
    while (y > 0) {
        // If y is odd, multiply x with the result
        if (y & 1)
            res = (res * x) % p;
        // y must be even now
        y = y >> 1; // y = y/2
        x = (x * x) % p; // Change x to x^2
    }
    return res;
}
