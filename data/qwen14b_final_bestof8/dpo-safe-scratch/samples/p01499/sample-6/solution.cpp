#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

int main() {
    int N, T;
    cin >> N >> T;
    vector<int> D(N);
    for (auto& d : D) cin >> d;

    // Sort difficulties to make it easier to count valid permutations
    sort(D.begin(), D.end());

    vector<long long> dp(N, 0);
    dp[0] = 1; // There's one way to play the first stage

    for (int i = 1; i < N; ++i) {
        dp[i] = dp[i - 1]; // Start with the same number of ways as the previous stage
        for (int j = i - 1; j >= 0 && D[i] - D[j] <= T; --j) {
            dp[i] = (dp[i] + dp[j]) % MOD;
        }
    }

    cout << dp[N - 1] << endl;

    return 0;
}
