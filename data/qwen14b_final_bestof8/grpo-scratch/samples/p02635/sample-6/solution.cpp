#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int MOD = 998244353;

int main() {
    string S;
    long long K;
    cin >> S >> K;

    int n = S.size();
    int zeros = 0, ones = 0;
    for (char c : S) {
        if (c == '0') zeros++;
        else ones++;
    }

    // If there are no '0's or no '1's, the string remains the same
    if (zeros == 0 || ones == 0) {
        cout << 1 << endl;
        return 0;
    }

    // Calculate the number of distinct strings
    // Each operation can be seen as a combination of moving '1's to the left of '0's
    // The number of distinct strings is given by the number of ways to arrange '0's and '1's
    // which is (zeros + ones)! / (zeros! * ones!)
    // Since K is very large, we only need to consider the number of '0's and '1's

    // Calculate the factorial modulo MOD
    vector<long long> fact(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    // Calculate the modular inverse using Fermat's little theorem
    auto modInverse = [&](long long x) {
        return power(x, MOD - 2);
    };

    auto power = [&](long long x, long long y) {
        long long res = 1;
        while (y > 0) {
            if (y & 1) res = res * x % MOD;
            x = x * x % MOD;
            y >>= 1;
        }
        return res;
    };

    long long numerator = fact[zeros + ones];
    long long denominator = (fact[zeros] * fact[ones]) % MOD;
    long long denominator_inv = modInverse(denominator);

    long long result = numerator * denominator_inv % MOD;

    cout << result << endl;

    return 0;
}
