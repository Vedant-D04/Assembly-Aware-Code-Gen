#include <iostream>
#include <string>
using namespace std;

const int MOD = 998244353;

// Function to compute factorial modulo MOD
long long factorial(int n) {
    long long result = 1;
    for (int i = 2; i <= n; ++i) {
        result = (result * i) % MOD;
    }
    return result;
}

// Function to compute modular inverse using Fermat's Little Theorem
long long modInverse(long long a, int p) {
    return power(a, p - 2);
}

// Function to compute power modulo MOD
long long power(long long base, int exp) {
    long long result = 1;
    while (exp > 0) {
        if (exp & 1) {
            result = (result * base) % MOD;
        }
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return result;
}

// Function to compute binomial coefficient modulo MOD
long long binomialCoefficient(int n, int k) {
    if (k > n) return 0;
    long long numerator = factorial(n);
    long long denominator = (factorial(k) * factorial(n - k)) % MOD;
    return (numerator * modInverse(denominator, MOD)) % MOD;
}

int main() {
    string S;
    long long K;
    cin >> S >> K;
    
    int count_ones = 0;
    for (char c : S) {
        if (c == '1') {
            count_ones++;
        }
    }
    int count_zeros = S.size() - count_ones;
    
    // The number of distinct strings is the binomial coefficient C(count_ones + count_zeros, count_ones)
    long long result = binomialCoefficient(count_ones + count_zeros, count_ones);
    
    cout << result << endl;
    
    return 0;
}
