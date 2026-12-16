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

    // Sort difficulties to make it easier to count valid sequences
    sort(D.begin(), D.end());

    vector<long long> dp(N, 0);
    dp[0] = 1;

    for (int i = 1; i < N; ++i) {
        for (int j = max(0, i - T); j < i; ++j) {
            if (D[j] <= D[i]) {
                dp[i] = (dp[i] + dp[j]) % MOD;
            }
        }
    }

    long long result = 0;
    for (auto& d : dp) {
        result = (result + d) % MOD;
    }

    cout << result << endl;
    return 0;
}
