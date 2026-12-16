#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W, N;
    cin >> H >> W >> N;
    int sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    // Convert coordinates to 0-based index
    --sr;
    --sc;

    for (int i = 0; i < N; ++i) {
        char ts = S[i];
        char ta = T[i];

        // Check if Takahashi can remove the piece
        if ((ts == 'U' && sr == 0) || (ts == 'D' && sr == H - 1) ||
            (ts == 'L' && sc == 0) || (ts == 'R' && sc == W - 1)) {
            cout << "YES\n";
            return 0;
        }

        // Check if Aoki can keep the piece on the grid
        if ((ta == 'U' && sr > 0) || (ta == 'D' && sr < H - 1) ||
            (ta == 'L' && sc > 0) || (ta == 'R' && sc < W - 1)) {
            if (ts != ta) {
                cout << "YES\n";
                return 0;
            }
        }

        // Move the piece according to Takahashi's move
        if (ts == 'U') --sr;
        else if (ts == 'D') ++sr;
        else if (ts == 'L') --sc;
        else if (ts == 'R') ++sc;
    }

    // If the loop completes, the piece is still on the grid
    cout << "NO\n";
    return 0;
}
