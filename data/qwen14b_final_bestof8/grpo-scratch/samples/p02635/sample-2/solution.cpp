#include <iostream>
#include <vector>
#include <numeric>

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
    return binpow(a, p - 2, p);
}

// Function to compute power modulo p
long long binpow(long long a, long long b, int p) {
    if (b == 0)
        return 1;
    long long res = binpow(a, b / 2, p);
    res = res * res % p;
    if (b % 2)
        return res * a % p;
    else
        return res;
}

// Function to compute nCr % MOD
long long nCr(int n, int r, const vector<long long>& fact) {
    if (r > n)
        return 0;
    return fact[n] * modInverse(fact[r], MOD) % MOD * modInverse(fact[n - r], MOD) % MOD;
}

int main() {
    string S;
    int K;
    cin >> S >> K;

    int zeroCount = 0, oneCount = 0;
    for (char c : S) {
        if (c == '0')
            zeroCount++;
        else
            oneCount++;
    }

    // Calculate the number of distinct strings using combinations
    vector<long long> fact = factorial(zeroCount + oneCount);
    long long result = nCr(zeroCount + oneCount, zeroCount, fact);

    cout << result << endl;

    return 0;
}
