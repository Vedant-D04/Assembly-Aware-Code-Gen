#include <iostream>
#include <vector>

const int MOD = 998244353;

// Function to compute (base^exp) % MOD
long long power(long long base, long long exp) {
    long long result = 1;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return result;
}

// Function to compute nCr % MOD using Fermat's Little Theorem
long long nCr(int n, int r) {
    if (r > n) return 0;
    long long num = 1, den = 1;
    for (int i = 0; i < r; ++i) {
        num = (num * (n - i)) % MOD;
        den = (den * (i + 1)) % MOD;
    }
    return (num * power(den, MOD - 2)) % MOD;
}

int main() {
    std::string S;
    long long K;
    std::cin >> S >> K;

    int n0 = 0, n1 = 0;
    for (char c : S) {
        if (c == '0') ++n0;
        else ++n1;
    }

    // The number of distinct strings is given by the number of ways to choose n1 positions out of n0 + n1
    long long result = nCr(n0 + n1, n1);

    std::cout << result << std::endl;
    return 0;
}
