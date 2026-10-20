#include <iostream>
#include <vector>
#include <numeric>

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

// Function to compute modular inverse using Fermat's little theorem
long long power(long long base, int exp, int mod);

long long modInverse(long long a, int p) {
    return power(a, p - 2, p);
}

// Function to compute power with modulo
long long power(long long base, int exp, int mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

// Function to compute multinomial coefficient modulo MOD
long long multinomialCoefficient(int n, const vector<int>& parts) {
    long long numerator = factorial(n);
    long long denominator = 1;
    for (int part : parts) {
        denominator = (denominator * factorial(part)) % MOD;
    }
    return (numerator * modInverse(denominator, MOD)) % MOD;
}

int main() {
    int N, M;
    cin >> N >> M;

    // Calculate the number of ways to partition 3N into N groups of 3
    vector<int> parts(N, 3);
    long long result = multinomialCoefficient(3 * N, parts);

    cout << result << endl;
    return 0;
}
