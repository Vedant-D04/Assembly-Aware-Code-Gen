#include <iostream>
#include <string>
#include <vector>

using namespace std;

typedef long long ll;

const int MAXN = 18;
const ll MOD = 1e9 + 7;

ll dp[1 << MAXN][MAXN + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    int len = 2 * N;
    fill(dp[0], dp[1 << len], 0);
    dp[0][0] = 1;

    for (int mask = 0; mask < (1 << len); ++mask) {
        for (int i = 0; i < len; ++i) {
            if (mask & (1 << i)) {
                int j = len - 1 - i;
                if (S[i] == S[j]) {
                    dp[mask][__builtin_popcount(mask)] += dp[mask ^ (1 << i)][__builtin_popcount(mask) - 1];
                    dp[mask][__builtin_popcount(mask)] %= MOD;
                }
            }
        }
    }

    ll result = 0;
    for (int mask = 0; mask < (1 << len); ++mask) {
        if (__builtin_popcount(mask) == N) {
            result += dp[mask][N];
            result %= MOD;
        }
    }

    cout << result << '\n';

    return 0;
}
