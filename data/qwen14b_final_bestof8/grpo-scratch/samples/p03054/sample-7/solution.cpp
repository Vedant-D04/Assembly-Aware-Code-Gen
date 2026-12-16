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

    // Function to check if a position is within the grid
    auto isValid = [&](int r, int c) {
        return r >= 1 && r <= H && c >= 1 && c <= W;
    };

    // Directions for L, R, U, D
    int dr[] = {0, 0, -1, 1};
    int dc[] = {-1, 1, 0, 0};

    // Convert characters to indices
    auto dirIndex = [](char ch) {
        switch (ch) {
            case 'L': return 0;
            case 'R': return 1;
            case 'U': return 2;
            case 'D': return 3;
            default: return -1;
        }
    };

    // Simulate the game
    for (int i = 0; i < N; ++i) {
        int takashiMove = dirIndex(S[i]);
        int aokiMove = dirIndex(T[i]);

        // Takahashi's turn
        if (takashiMove != -1) {
            int nr = sr + dr[takashiMove];
            int nc = sc + dc[takashiMove];
            if (!isValid(nr, nc)) {
                cout << "NO";
                return 0;
            }
            sr = nr;
            sc = nc;
        }

        // Aoki's turn
        if (aokiMove != -1) {
            int nr = sr + dr[aokiMove];
            int nc = sc + dc[aokiMove];
            if (!isValid(nr, nc)) {
                cout << "NO";
                return 0;
            }
            sr = nr;
            sc = nc;
        }
    }

    // If the loop completes without removing the piece, it remains on the grid
    cout << "YES";
    return 0;
}
