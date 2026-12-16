#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

const int MOD = 1e9 + 7;

// Function to compute nCr % MOD
long long comb(int n, int r) {
    if (r > n - r) r = n - r;
    vector<long long> fact(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }
    return fact[n] * modInverse(fact[r]) % MOD * modInverse(fact[n - r]) % MOD;
}

// Function to compute modular inverse using Fermat's little theorem
long long modInverse(long long a) {
    return power(a, MOD - 2);
}

// Function to compute a^b % MOD
long long power(long long a, long long b) {
    if (b == 0) return 1;
    long long temp = power(a, b / 2);
    temp = temp * temp % MOD;
    if (b & 1) temp = temp * a % MOD;
    return temp;
}

int main() {
    int N;
    string S;
    cin >> N >> S;
    
    int black_count = 0;
    for (char c : S) {
        if (c == 'B') black_count++;
    }
    
    if (black_count != 2 * N) {
        cout << 0 << endl;
        return 0;
    }
    
    vector<int> positions;
    for (int i = 0; i < 2 * N; ++i) {
        if (S[i] == 'B') {
            positions.push_back(i);
        }
    }
    
    long long result = 1;
    for (int i = 0; i < N; ++i) {
        int gap = positions[i + 1] - positions[i] - 1;
        if (gap == 0) {
            result = 0;
            break;
        }
        result = result * comb(gap - 1, N - i - 1) % MOD;
    }
    
    cout << result << endl;
    return 0;
}
