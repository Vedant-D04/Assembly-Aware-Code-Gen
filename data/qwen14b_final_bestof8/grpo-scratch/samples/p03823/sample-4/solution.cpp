#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    long long N, A, B;
    cin >> N >> A >> B;
    
    vector<long long> S(N);
    for (long long &s : S) {
        cin >> s;
    }
    
    // Precompute prefix sums for combinations
    vector<int> comb(N + 1, 1);
    for (int i = 2; i <= N; ++i) {
        comb[i] = (comb[i - 1] * i) % MOD;
    }
    
    // Function to calculate modular inverse using Fermat's little theorem
    auto modInverse = [&](int a) {
        int m = MOD - 2;
        int result = 1;
        while (m > 0) {
            if (m % 2 == 1) {
                result = (result * a) % MOD;
            }
            a = (a * a) % MOD;
            m /= 2;
        }
        return result;
    };
    
    // Function to calculate nCr % MOD
    auto nCr = [&](int n, int r) {
        if (r > n) return 0LL;
        return (1LL * comb[n] * modInverse(comb[r]) % MOD) * modInverse(comb[n - r]) % MOD;
    };
    
    // Calculate the number of valid partitions
    int result = 0;
    for (int i = 0; i <= N; ++i) {
        // Check if we can partition the first i elements into X and the rest into Y
        bool valid = true;
        for (int j = 1; j < i; ++j) {
            if (S[j] - S[j - 1] < A) {
                valid = false;
                break;
            }
        }
        for (int j = i + 1; j < N; ++j) {
            if (S[j] - S[j - 1] < B) {
                valid = false;
                break;
            }
        }
        if (valid) {
            result = (result + nCr(N, i)) % MOD;
        }
    }
    
    cout << result << endl;
    
    return 0;
}
