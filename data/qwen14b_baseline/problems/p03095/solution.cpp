#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    vector<int> last(26, -1);
    vector<long long> dp(N + 1, 0);
    dp[0] = 1;

    for (int i = 1; i <= N; ++i) {
        dp[i] = (2 * dp[i - 1]) % MOD;
        if (last[S[i - 1] - 'a'] != -1) {
            dp[i] = (dp[i] - dp[last[S[i - 1] - 'a']] + MOD) % MOD;
        }
        last[S[i - 1] - 'a'] = i - 1;
    }

    cout << (dp[N] - 1 + MOD) % MOD << endl;

    return 0;
}
