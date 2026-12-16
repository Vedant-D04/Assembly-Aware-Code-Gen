#include <iostream>
#include <string>
using namespace std;

int main() {
    long long H, W, N;
    cin >> H >> W >> N;
    long long s_r, s_c;
    cin >> s_r >> s_c;
    string S, T;
    cin >> S >> T;

    // Convert starting position to 0-based index
    s_r--;
    s_c--;

    // Arrays to store the last move for each direction
    long long last_L = -1, last_R = -1, last_U = -1, last_D = -1;

    for (long long i = 0; i < N; ++i) {
        char takashi_move = S[i];
        char aoki_move = T[i];

        // Determine Takashi's move
        if (takashi_move == 'L') {
            if (s_c > 0) s_c--;
            else break;
        } else if (takashi_move == 'R') {
            if (s_c < W - 1) s_c++;
            else break;
        } else if (takashi_move == 'U') {
            if (s_r > 0) s_r--;
            else break;
        } else if (takashi_move == 'D') {
            if (s_r < H - 1) s_r++;
            else break;
        }

        // Determine Aoki's move
        if (aoki_move == 'L') {
            if (s_c > 0) s_c--;
            else break;
        } else if (aoki_move == 'R') {
            if (s_c < W - 1) s_c++;
            else break;
        } else if (aoki_move == 'U') {
            if (s_r > 0) s_r--;
            else break;
        } else if (aoki_move == 'D') {
            if (s_r < H - 1) s_r++;
            else break;
        }
    }

    // Check if the piece is still on the grid
    if (s_r >= 0 && s_r < H && s_c >= 0 && s_c < W) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }

    return 0;
}
