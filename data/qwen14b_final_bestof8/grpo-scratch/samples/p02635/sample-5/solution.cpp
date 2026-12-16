#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int MOD = 998244353;

// Function to compute x^y % MOD using binary exponentiation
long long power(long long x, long long y) {
    long long res = 1;
    x = x % MOD;
    while (y > 0) {
        if (y & 1)
            res = (res * x) % MOD;
        y = y >> 1;
        x = (x * x) % MOD;
    }
    return res;
}

// Function to compute binomial coefficient C(n, k) % MOD
long long binomialCoefficient(int n, int k) {
    vector<long long> fact(n + 1, 1);
    for (int i = 2; i <= n; ++i)
        fact[i] = (fact[i - 1] * i) % MOD;
    
    long long res = fact[n];
    res = (res * power(fact[k], MOD - 2)) % MOD;
    res = (res * power(fact[n - k], MOD - 2)) % MOD;
    return res;
}

int main() {
    string S;
    long long K;
    cin >> S >> K;

    int z = 0, o = 0;
    for (char c : S) {
        if (c == '0') ++z;
        else ++o;
    }

    // The number of distinct strings is given by the binomial coefficient C(z + o, o)
    long long result = binomialCoefficient(z + o, o);

    cout << result << endl;

    return 0;
}
