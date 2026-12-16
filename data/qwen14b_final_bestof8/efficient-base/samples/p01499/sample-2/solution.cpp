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
    for (int &d : D) {
        cin >> d;
    }

    vector<int> dp(N + 1, 0);
    dp[0] = 1;

    for (int i = 0; i < N; ++i) {
        for (int j = min(i, T); j >= 0; --j) {
            if (D[i] >= D[i - j]) {
                dp[i + 1] = (dp[i + 1] + dp[i - j]) % MOD;
            }
        }
    }

    cout << dp[N] << '\n';

    return 0;
}
