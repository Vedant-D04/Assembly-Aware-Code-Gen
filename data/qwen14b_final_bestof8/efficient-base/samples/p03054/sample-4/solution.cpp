#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long H, W, N;
    long long s_r, s_c;
    string S, T;

    cin >> H >> W >> N;
    cin >> s_r >> s_c;
    cin >> S >> T;

    long long r = s_r - 1, c = s_c - 1;

    for (long long i = 0; i < N; ++i) {
        char takashi_move = S[i];
        char aoki_move = T[i];

        // Takashi's turn
        if (takashi_move == 'L') {
            --c;
        } else if (takashi_move == 'R') {
            ++c;
        } else if (takashi_move == 'U') {
            --r;
        } else if (takashi_move == 'D') {
            ++r;
        }

        // Check if out of bounds after Takashi's move
        if (r < 0 || r >= H || c < 0 || c >= W) {
            cout << "NO\n";
            return 0;
        }

        // Aoki's turn
        if (aoki_move == 'L') {
            --c;
        } else if (aoki_move == 'R') {
            ++c;
        } else if (aoki_move == 'U') {
            --r;
        } else if (aoki_move == 'D') {
            ++r;
        }

        // Check if out of bounds after Aoki's move
        if (r < 0 || r >= H || c < 0 || c >= W) {
            cout << "NO\n";
            return 0;
        }
    }

    cout << "YES\n";
    return 0;
}
