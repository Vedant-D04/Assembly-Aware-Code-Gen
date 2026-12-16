#include <iostream>
#include <string>

using namespace std;

int main() {
    int H, W, N;
    cin >> H >> W >> N;
    int sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    // Directions for L, R, U, D
    const int dx[] = {0, 0, -1, 1};
    const int dy[] = {-1, 1, 0, 0};

    // Convert characters to indices
    auto dir = [](char c) -> int {
        if (c == 'L') return 0;
        if (c == 'R') return 1;
        if (c == 'U') return 2;
        if (c == 'D') return 3;
        return -1;
    };

    // Initial position
    int x = sr, y = sc;

    for (int i = 0; i < N; ++i) {
        bool removed = false;
        int s_move = dir(S[i]);
        int t_move = dir(T[i]);

        // Takahashi's move
        if (s_move != -1) {
            int nx = x + dx[s_move];
            int ny = y + dy[s_move];
            if (nx >= 1 && nx <= H && ny >= 1 && ny <= W) {
                x = nx;
                y = ny;
                removed = true;
            }
        }

        // Aoki's move
        if (!removed && t_move != -1) {
            int nx = x + dx[t_move];
            int ny = y + dy[t_move];
            if (nx >= 1 && nx <= H && ny >= 1 && ny <= W) {
                x = nx;
                y = ny;
            }
        }
    }

    // Check if the piece is still on the grid
    if (x >= 1 && x <= H && y >= 1 && y <= W) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }

    return 0;
}
