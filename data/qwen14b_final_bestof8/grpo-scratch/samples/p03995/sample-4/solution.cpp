#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int R, C;
    cin >> R >> C;
    int N;
    cin >> N;

    vector<vector<int>> grid(R + 1, vector<int>(C + 1, -1));
    for(int i = 0; i < N; ++i) {
        int r, c, a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }

    // Check all 2x2 squares
    for(int r = 1; r <= R - 1; ++r) {
        for(int c = 1; c <= C - 1; ++c) {
            int a = grid[r][c];
            int b = grid[r][c + 1];
            int d = grid[r + 1][c];
            int e = grid[r + 1][c + 1];

            // If all four cells are filled, check the condition
            if(a != -1 && b != -1 && d != -1 && e != -1) {
                if(a + e != b + d) {
                    cout << "No\n";
                    return 0;
                }
            }
            // If some cells are not filled, determine the values needed
            else if(a != -1 && b != -1 && d != -1) {
                e = b + d - a;
                if(e < 0 || e > 1e9) {
                    cout << "No\n";
                    return 0;
                }
                grid[r + 1][c + 1] = e;
            }
            else if(a != -1 && b != -1 && e != -1) {
                d = a + e - b;
                if(d < 0 || d > 1e9) {
                    cout << "No\n";
                    return 0;
                }
                grid[r + 1][c] = d;
            }
            else if(a != -1 && d != -1 && e != -1) {
                b = a + e - d;
                if(b < 0 || b > 1e9) {
                    cout << "No\n";
                    return 0;
                }
                grid[r][c + 1] = b;
            }
            else if(b != -1 && d != -1 && e != -1) {
                a = b + d - e;
                if(a < 0 || a > 1e9) {
                    cout << "No\n";
                    return 0;
                }
                grid[r][c] = a;
            }
        }
    }

    // Ensure all filled values are non-negative
    for(int r = 1; r <= R; ++r) {
        for(int c = 1; c <= C; ++c) {
            if(grid[r][c] != -1 && grid[r][c] < 0) {
                cout << "No\n";
                return 0;
            }
        }
    }

    cout << "Yes\n";
    return 0;
}
