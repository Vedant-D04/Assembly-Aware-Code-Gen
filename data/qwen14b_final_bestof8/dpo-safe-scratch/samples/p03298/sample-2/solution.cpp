#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

typedef long long ll;

ll dp[19][19][1 << 18];

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    dp[0][0][0] = 1;
    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j <= i; ++j) {
            for (int mask = 0; mask < (1 << i); ++mask) {
                if (dp[i - 1][j][mask >> 1]) {
                    if (S[i - 1] == S[2 * N - i] && (mask & 1) == 0) {
                        dp[i][j][mask] += dp[i - 1][j][mask >> 1];
                    }
                    if (S[i - 1] != S[2 * N - i] && (mask & 1)) {
                        dp[i][j][mask] += dp[i - 1][j][mask >> 1];
                    }
                }
            }
        }
    }

    ll result = 0;
    for (int i = 0; i < (1 << N); ++i) {
        result += dp[N][N][i];
    }

    cout << result << endl;
    return 0;
}
