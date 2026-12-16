#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

ull dp[1 << 18][18];

int main() {
    int N;
    string S;
    cin >> N >> S;
    int len = 2 * N;

    dp[0][0] = 1;
    for (int i = 0; i < (1 << len); ++i) {
        int cnt = __builtin_popcount(i);
        if (cnt > N) continue;
        int j = cnt - 1;
        if (i & (1 << (len - 1 - j))) {
            dp[i][j] += dp[i ^ (1 << (len - 1 - j))][j];
        }
        if (i & (1 << j)) {
            dp[i][j] += dp[i ^ (1 << j)][j];
        }
        if (j > 0 && S[j] == S[len - 1 - j]) {
            dp[i][j] += dp[i ^ (1 << j) ^ (1 << (len - 1 - j))][j - 1];
        }
    }

    cout << dp[(1 << len) - 1][N] << endl;
    return 0;
}
