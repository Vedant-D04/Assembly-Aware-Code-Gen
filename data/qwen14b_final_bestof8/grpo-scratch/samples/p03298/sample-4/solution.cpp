#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

typedef long long ll;

ll dp[1 << 18][18][18];

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    ll total_ways = (1LL << (2 * N));

    for (int mask = 0; mask < (1 << (2 * N)); ++mask) {
        bool valid = true;
        for (int i = 0; i < N; ++i) {
            if ((mask & (1 << i)) && (mask & (1 << (2 * N - 1 - i)))) {
                if (S[i] != S[2 * N - 1 - i]) {
                    valid = false;
                    break;
                }
            }
        }
        if (valid) {
            string red, blue;
            for (int i = 0; i < N; ++i) {
                if (mask & (1 << i)) {
                    red += S[i];
                }
                if (mask & (1 << (2 * N - 1 - i))) {
                    blue += S[2 * N - 1 - i];
                }
            }
            if (red == string(blue.rbegin(), blue.rend())) {
                ++dp[mask][0][0];
            }
        }
    }

    for (int mask = 0; mask < (1 << (2 * N)); ++mask) {
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                if (mask & (1 << i)) {
                    dp[mask][i + 1][j] += dp[mask ^ (1 << i)][i][j];
                }
                if (mask & (1 << (2 * N - 1 - i))) {
                    dp[mask][i][j + 1] += dp[mask ^ (1 << (2 * N - 1 - i))][i][j];
                }
            }
        }
    }

    ll result = 0;
    for (int i = 0; i <= N; ++i) {
        result += dp[(1 << (2 * N)) - 1][i][N - i];
    }

    cout << result << endl;

    return 0;
}
