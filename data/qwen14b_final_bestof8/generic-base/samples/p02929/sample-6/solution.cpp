#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string S;
    cin >> S;

    vector<int> black(N + 1), white(N + 1);

    // Count the number of black and white squares up to each index
    for (int i = 0; i < 2 * N; ++i) {
        if (S[i] == 'B') {
            black[i / 2 + 1] = black[i / 2] + 1;
            white[i / 2 + 1] = white[i / 2];
        } else {
            white[i / 2 + 1] = white[i / 2] + 1;
            black[i / 2 + 1] = black[i / 2];
        }
    }

    // Calculate the number of ways to make all squares white
    int total_ways = 1;
    int current_black = 0;
    int current_white = 0;

    for (int i = 0; i < N; ++i) {
        int required_black = (i + 1) % 2;
        int required_white = N - i - required_black;

        if (black[2 * i + 1] - current_black < required_black || white[2 * i + 1] - current_white < required_white) {
            cout << 0 << '\n';
            return 0;
        }

        int ways = (black[2 * i + 1] - current_black - required_black + 1) * (white[2 * i + 1] - current_white - required_white + 1);
        total_ways = (1LL * total_ways * ways) % MOD;

        current_black += required_black;
        current_white += required_white;
    }

    cout << total_ways << '\n';
    return 0;
}
