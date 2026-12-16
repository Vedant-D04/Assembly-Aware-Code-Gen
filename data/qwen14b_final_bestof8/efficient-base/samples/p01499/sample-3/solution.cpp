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

    vector<int> difficulties(N);
    for (int &d : difficulties) {
        cin >> d;
    }

    vector<long long> dp(N + 1, 0);
    dp[0] = 1;

    for (int i = 0; i < N; ++i) {
        vector<long long> new_dp(N + 1, 0);
        for (int j = 0; j <= N; ++j) {
            if (dp[j] == 0) continue;
            for (int k = 0; k <= T && j + k <= N; ++k) {
                if (difficulties[i] >= difficulties[j + k - 1]) {
                    new_dp[j + k] = (new_dp[j + k] + dp[j]) % MOD;
                }
            }
        }
        dp = move(new_dp);
    }

    long long result = 0;
    for (long long x : dp) {
        result = (result + x) % MOD;
    }

    cout << result << '\n';

    return 0;
}
