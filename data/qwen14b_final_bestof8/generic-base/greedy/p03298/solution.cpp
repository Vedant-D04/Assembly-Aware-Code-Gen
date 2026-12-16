#include <iostream>
#include <string>
#include <vector>

using namespace std;

typedef unsigned long long ull;

ull dp[19][19][1 << 18];

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    dp[0][0][0] = 1;
    for (int i = 0; i < 2 * N; ++i) {
        for (int j = 0; j <= N; ++j) {
            for (int k = 0; k <= N; ++k) {
                for (int mask = 0; mask < (1 << N); ++mask) {
                    if (dp[j][k][mask] == 0) continue;
                    if (i < N) {
                        dp[j + 1][k][mask | (1 << i)] += dp[j][k][mask];
                    }
                    if (i >= N) {
                        dp[j][k + 1][mask] += dp[j][k][mask];
                    }
                }
            }
        }
    }

    ull result = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        bool valid = true;
        for (int i = 0; i < N; ++i) {
            if ((mask & (1 << i)) && S[i] != S[2 * N - 1 - i]) {
                valid = false;
                break;
            }
        }
        if (valid) {
            result += dp[N][N][mask];
        }
    }

    cout << result << endl;
    return 0;
}
