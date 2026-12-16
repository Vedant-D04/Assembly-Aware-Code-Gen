#include <iostream>
#include <string>

using namespace std;

int main() {
    long long H, W, N;
    cin >> H >> W >> N;
    long long sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    // Determine the final position if both players play optimally
    for (long long i = 0; i < N; ++i) {
        // Takahashi's turn
        if (S[i] == 'L' && sc > 1) --sc;
        else if (S[i] == 'R' && sc < W) ++sc;
        else if (S[i] == 'U' && sr > 1) --sr;
        else if (S[i] == 'D' && sr < H) ++sr;

        // Aoki's turn
        if (T[i] == 'L' && sc > 1) --sc;
        else if (T[i] == 'R' && sc < W) ++sc;
        else if (T[i] == 'U' && sr > 1) --sr;
        else if (T[i] == 'D' && sr < H) ++sr;
    }

    // Check if the piece is still on the grid
    if (sr >= 1 && sr <= H && sc >= 1 && sc <= W) {
        cout << "YES";
    } else {
        cout << "NO";
    }

    return 0;
}
