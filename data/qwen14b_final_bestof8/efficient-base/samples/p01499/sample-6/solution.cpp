#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, T;
    cin >> N >> T;

    vector<int> D(N);
    for (int &d : D) cin >> d;

    vector<int> dp(T + 1, 0);
    dp[0] = 1;

    for (int i = 1; i <= N; ++i) {
        for (int j = T; j >= 0; --j) {
            if (j == 0) {
                dp[j] = dp[j] * (D[i - 1] >= D[i - 2] ? 1 : 0) % MOD;
            } else {
                dp[j] = (dp[j] + dp[j - 1]) % MOD;
                if (D[i - 1] < D[i - 2]) dp[j] = (dp[j] - dp[T] + MOD) % MOD;
            }
        }
    }

    int result = 0;
    for (int j = 0; j <= T; ++j) {
        result = (result + dp[j]) % MOD;
    }

    cout << result << '\n';

    return 0;
}
