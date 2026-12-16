#include <iostream>
#include <string>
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

    // Initialize boundaries
    int min_r = 1, max_r = H, min_c = 1, max_c = W;

    for (int i = 0; i < N; ++i) {
        char S_move = S[i];
        char T_move = T[i];

        // Takahashi's turn
        if (S_move == 'L') {
            if (sc > min_c) sc--;
        } else if (S_move == 'R') {
            if (sc < max_c) sc++;
        } else if (S_move == 'U') {
            if (sr > min_r) sr--;
        } else if (S_move == 'D') {
            if (sr < max_r) sr++;
        }

        // Check if piece is out of bounds
        if (sc < min_c || sc > max_c || sr < min_r || sr > max_r) {
            cout << "NO\n";
            return 0;
        }

        // Aoki's turn
        if (T_move == 'L') {
            if (sc > min_c) sc--;
        } else if (T_move == 'R') {
            if (sc < max_c) sc++;
        } else if (T_move == 'U') {
            if (sr > min_r) sr--;
        } else if (T_move == 'D') {
            if (sr < max_r) sr++;
        }

        // Update boundaries
        if (sc == min_c) min_c++;
        if (sc == max_c) max_c--;
        if (sr == min_r) min_r++;
        if (sr == max_r) max_r--;

        // Check if piece is out of bounds
        if (sc < min_c || sc > max_c || sr < min_r || sr > max_r) {
            cout << "NO\n";
            return 0;
        }
    }

    cout << "YES\n";
    return 0;
}
