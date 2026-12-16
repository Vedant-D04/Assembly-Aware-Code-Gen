#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W, N;
    int sr, sc;
    string S, T;

    cin >> H >> W >> N;
    cin >> sr >> sc;
    cin >> S >> T;

    // Adjust to 0-based index
    sr--; sc--;

    // Arrays to track the last possible positions
    int last_left[H][W] = {};
    int last_right[H][W] = {};
    int last_up[H][W] = {};
    int last_down[H][W] = {};

    // Initialize the last positions
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            last_left[i][j] = j - 1;
            last_right[i][j] = j + 1;
            last_up[i][j] = i - 1;
            last_down[i][j] = i + 1;
        }
    }

    // Simulate the game
    for (int step = 0; step < N; ++step) {
        char takashi_move = S[step];
        char aoki_move = T[step];

        // Determine possible moves
        int new_sr = sr;
        int new_sc = sc;

        // Takashi's move
        if (takashi_move == 'L') {
            new_sc = last_left[sr][sc];
        } else if (takashi_move == 'R') {
            new_sc = last_right[sr][sc];
        } else if (takashi_move == 'U') {
            new_sr = last_up[sr][sc];
        } else if (takashi_move == 'D') {
            new_sr = last_down[sr][sc];
        }

        // Check if out of bounds
        if (new_sr < 0 || new_sr >= H || new_sc < 0 || new_sc >= W) {
            cout << "YES\n";
            return 0;
        }

        // Aoki's move
        if (aoki_move == 'L') {
            new_sc = last_left[new_sr][new_sc];
        } else if (aoki_move == 'R') {
            new_sc = last_right[new_sr][new_sc];
        } else if (aoki_move == 'U') {
            new_sr = last_up[new_sr][new_sc];
        } else if (aoki_move == 'D') {
            new_sr = last_down[new_sr][new_sc];
        }

        // Check if out of bounds
        if (new_sr < 0 || new_sr >= H || new_sc < 0 || new_sc >= W) {
            cout << "YES\n";
            return 0;
        }

        // Update current position
        sr = new_sr;
        sc = new_sc;
    }

    // If we reach here, Aoki kept the piece on the grid
    cout << "NO\n";
    return 0;
}
