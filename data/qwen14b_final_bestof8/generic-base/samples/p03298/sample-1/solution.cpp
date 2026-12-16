#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

ull dp[1 << 18][18];

int main() {
    int N;
    string S;
    cin >> N >> S;

    // Initialize dp array
    for (int i = 0; i < (1 << N); ++i) {
        for (int j = 0; j < N; ++j) {
            dp[i][j] = 0;
        }
    }

    // Base case: single character palindromes
    for (int i = 0; i < (1 << N); ++i) {
        dp[i][0] = 1;
    }

    // Fill the dp table
    for (int l = 1; l < N; ++l) {
        for (int mask = 0; mask < (1 << N); ++mask) {
            for (int i = 0; i < N; ++i) {
                if ((mask & (1 << i)) == 0 || (mask & (1 << (N - 1 - i))) == 0) continue;
                if (S[i] != S[N - 1 - i]) continue;
                dp[mask][l] += dp[mask ^ (1 << i) ^ (1 << (N - 1 - i))][l - 1];
            }
        }
    }

    ull result = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        result += dp[mask][N - 1];
    }

    cout << result << endl;
    return 0;
}
