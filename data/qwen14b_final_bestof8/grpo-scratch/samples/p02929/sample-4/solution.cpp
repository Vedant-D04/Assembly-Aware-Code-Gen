#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

// Function to compute factorial modulo MOD
vector<long long> factorial(int n) {
    vector<long long> fact(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }
    return fact;
}

// Function to compute modular inverse using Fermat's little theorem
long long modInverse(long long x) {
    return x == 1 ? 1 : modInverse(MOD - MOD / x) * (MOD - MOD / x) % MOD;
}

// Function to compute nCr modulo MOD
long long nCr(const vector<long long>& fact, int n, int r) {
    if (r > n) return 0;
    return fact[n] * modInverse(fact[r]) % MOD * modInverse(fact[n - r]) % MOD;
}

int main() {
    int N;
    string S;
    cin >> N >> S;

    // Count the number of black and white squares
    int black_count = 0;
    int white_count = 0;
    for (char c : S) {
        if (c == 'B') ++black_count;
        else ++white_count;
    }

    // If the number of black squares is not even, it's impossible to make all squares white
    if (black_count % 2 != 0) {
        cout << 0 << endl;
        return 0;
    }

    // Calculate the number of ways to pair up the black squares
    vector<long long> fact = factorial(N);
    int pairs = black_count / 2;
    long long ways = nCr(fact, N, pairs);

    // Calculate the number of ways to arrange the remaining white squares
    long long white_ways = 1;
    for (int i = 0; i < white_count; ++i) {
        white_ways = white_ways * (N - pairs + i) % MOD;
    }

    // The total number of ways is the product of the two
    long long result = ways * white_ways % MOD;
    cout << result << endl;

    return 0;
}
