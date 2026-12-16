#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1e9 + 7;

long long modPow(long long base, long long exponent) {
    long long result = 1;
    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = (result * base) % MOD;
        }
        base = (base * base) % MOD;
        exponent /= 2;
    }
    return result;
}

int main() {
    int N;
    cin >> N;
    vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        cin >> h[i];
    }

    long long dp[N][min(100, h.back()) + 1];
    memset(dp, 0, sizeof(dp));

    // Base case: There's one way to paint the first square
    dp[0][1] = 1;

    for (int i = 1; i < N; ++i) {
        for (int j = 1; j <= min(100, h[i]); ++j) {
            // The current square can be painted red or blue
            dp[i][j] = (dp[i - 1][j] + dp[i][j - 1]) % MOD;
        }
    }

    long long ans = 0;
    for (int j = 1; j <= min(100, h.back()); ++j) {
        ans = (ans + dp[N - 1][j]) % MOD;
    }

    cout << ans << endl;

    return 0;
}
