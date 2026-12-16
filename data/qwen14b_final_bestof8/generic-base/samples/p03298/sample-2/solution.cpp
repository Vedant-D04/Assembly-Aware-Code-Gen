#include <iostream>
#include <string>
#include <vector>

using namespace std;

typedef unsigned long long ull;

ull dp[19][19][256];

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    // Initialize dp array
    for (int i = 0; i <= N; ++i) {
        for (int j = 0; j <= N; ++j) {
            for (int k = 0; k < 256; ++k) {
                dp[i][j][k] = 0;
            }
        }
    }

    dp[0][0][0] = 1;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= i; ++j) {
            for (int k = 0; k < 256; ++k) {
                if (dp[i][j][k] == 0) continue;
                char red = S[i];
                char blue = S[N * 2 - 1 - i];
                dp[i + 1][j][k | (red << 8)] += dp[i][j][k];
                dp[i + 1][j + 1][(k << 8) | blue] += dp[i][j][k];
            }
        }
    }

    ull result = 0;
    for (int j = 0; j <= N; ++j) {
        for (int k = 0; k < 256; ++k) {
            if ((k >> 8) == (k & 255)) {
                result += dp[N][j][k];
            }
        }
    }

    cout << result << endl;

    return 0;
}
