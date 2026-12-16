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

    // Adjusting coordinates to be zero-indexed
    --sr;
    --sc;

    // Determine if Takahashi can force the piece off the board
    for (int i = 0; i < N; ++i) {
        bool takahashi_can_remove = false;
        bool aoki_can_stay = false;

        // Check if Takahashi can remove the piece
        if (S[i] == 'L' && sc > 0) takahashi_can_remove = true;
        else if (S[i] == 'R' && sc < W - 1) takahashi_can_remove = true;
        else if (S[i] == 'U' && sr > 0) takahashi_can_remove = true;
        else if (S[i] == 'D' && sr < H - 1) takahashi_can_remove = true;

        // Check if Aoki can keep the piece on the board
        if (T[i] == 'L' && sc > 0) aoki_can_stay = true;
        else if (T[i] == 'R' && sc < W - 1) aoki_can_stay = true;
        else if (T[i] == 'U' && sr > 0) aoki_can_stay = true;
        else if (T[i] == 'D' && sr < H - 1) aoki_can_stay = true;

        // If Takahashi can remove and Aoki cannot stay, piece is removed
        if (takahashi_can_remove && !aoki_can_stay) {
            cout << "NO";
            return 0;
        }

        // Move the piece according to Aoki's move
        if (T[i] == 'L' && sc > 0) --sc;
        else if (T[i] == 'R' && sc < W - 1) ++sc;
        else if (T[i] == 'U' && sr > 0) --sr;
        else if (T[i] == 'D' && sr < H - 1) ++sr;
    }

    // If we reach here, the piece is still on the board
    cout << "YES";
    return 0;
}
