#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int MOD = 998244353;

// Function to calculate factorial modulo MOD
long long factorial(int n) {
    long long res = 1;
    for (int i = 2; i <= n; ++i) {
        res = res * i % MOD;
    }
    return res;
}

// Function to calculate modular inverse using Fermat's little theorem
long long modInverse(long long a, long long m) {
    return power(a, m - 2);
}

// Function to calculate (base^exp) % MOD
long long power(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return result;
}

// Function to calculate nCr % MOD
long long nCr(int n, int r) {
    if (r > n) return 0;
    long long num = factorial(n);
    long long denom = (factorial(r) * factorial(n - r)) % MOD;
    return (num * modInverse(denom, MOD)) % MOD;
}

int main() {
    string S;
    long long K;
    cin >> S >> K;

    int n = S.size();
    int zeros = 0, ones = 0;
    for (char c : S) {
        if (c == '0') ++zeros;
        else ++ones;
    }

    // Calculate the number of valid strings
    long long result = 0;
    for (int i = 0; i <= min(zeros, ones); ++i) {
        long long ways = nCr(n, 2 * i);
        if (K >= i) {
            result = (result + ways) % MOD;
        } else {
            break;
        }
    }

    cout << result << endl;
    return 0;
}
