#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C, N;
    cin >> R >> C >> N;

    vector<vector<int>> grid(R + 1, vector<int>(C + 1, -1));

    for (int i = 0; i < N; ++i) {
        int r, c, a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }

    bool possible = true;

    for (int r = 1; r <= R - 1; ++r) {
        for (int c = 1; c <= C - 1; ++c) {
            int tl = grid[r][c];
            int tr = grid[r][c + 1];
            int bl = grid[r + 1][c];
            int br = grid[r + 1][c + 1];

            if (tl == -1) {
                if (tr != -1 && bl != -1) {
                    tl = tr + bl - br;
                    if (tl < 0) possible = false;
                } else if (tr != -1 && br != -1) {
                    tl = br - tr;
                    if (tl < 0) possible = false;
                } else if (bl != -1 && br != -1) {
                    tl = br - bl;
                    if (tl < 0) possible = false;
                }
                grid[r][c] = tl;
            } else if (tr == -1) {
                if (tl != -1 && bl != -1) {
                    tr = tl + br - bl;
                    if (tr < 0) possible = false;
                } else if (tl != -1 && br != -1) {
                    tr = br - bl;
                    if (tr < 0) possible = false;
                } else if (bl != -1 && br != -1) {
                    tr = bl - br;
                    if (tr < 0) possible = false;
                }
                grid[r][c + 1] = tr;
            } else if (bl == -1) {
                if (tl != -1 && tr != -1) {
                    bl = tl + br - tr;
                    if (bl < 0) possible = false;
                } else if (tl != -1 && br != -1) {
                    bl = br - tr;
                    if (bl < 0) possible = false;
                } else if (tr != -1 && br != -1) {
                    bl = tr - br;
                    if (bl < 0) possible = false;
                }
                grid[r + 1][c] = bl;
            } else if (br == -1) {
                if (tl != -1 && tr != -1) {
                    br = tl + tr - bl;
                    if (br < 0) possible = false;
                } else if (tl != -1 && bl != -1) {
                    br = tl - bl;
                    if (br < 0) possible = false;
                } else if (tr != -1 && bl != -1) {
                    br = bl - tr;
                    if (br < 0) possible = false;
                }
                grid[r + 1][c + 1] = br;
            }

            if (!possible) break;
        }
        if (!possible) break;
    }

    cout << (possible ? "Yes" : "No") << "\n";
    return 0;
}
