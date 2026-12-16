#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int R, C, N;
    cin >> R >> C >> N;

    vector<vector<ll>> grid(R + 1, vector<ll>(C + 1, -1));
    for (int i = 0; i < N; ++i) {
        int r, c;
        ll a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }

    // Check the 2x2 subgrids
    for (int r = 1; r <= R - 1; ++r) {
        for (int c = 1; c <= C - 1; ++c) {
            ll a = grid[r][c];
            ll b = grid[r][c + 1];
            ll c_val = grid[r + 1][c];
            ll d = grid[r + 1][c + 1];

            if (a == -1 && b == -1 && c_val == -1 && d == -1) {
                // All unknowns, no conflict
                continue;
            } else if (a == -1 && b == -1 && c_val != -1 && d != -1) {
                a = d - c_val;
                b = c_val - d;
                if (a < 0 || b < 0) {
                    cout << "No\n";
                    return 0;
                }
                grid[r][c] = a;
                grid[r][c + 1] = b;
            } else if (a == -1 && c_val == -1 && b != -1 && d != -1) {
                a = d - b;
                c_val = b - d;
                if (a < 0 || c_val < 0) {
                    cout << "No\n";
                    return 0;
                }
                grid[r][c] = a;
                grid[r + 1][c] = c_val;
            } else if (b == -1 && d == -1 && a != -1 && c_val != -1) {
                b = a - c_val;
                d = c_val - a;
                if (b < 0 || d < 0) {
                    cout << "No\n";
                    return 0;
                }
                grid[r][c + 1] = b;
                grid[r + 1][c + 1] = d;
            } else if (a == -1 && b != -1 && c_val != -1 && d != -1) {
                if (b + c_val != d + a) {
                    cout << "No\n";
                    return 0;
                }
            } else if (a != -1 && b == -1 && c_val != -1 && d != -1) {
                if (a + d != b + c_val) {
                    cout << "No\n";
                    return 0;
                }
            } else if (a != -1 && b != -1 && c_val == -1 && d != -1) {
                if (a + d != b + c_val) {
                    cout << "No\n";
                    return 0;
                }
            } else if (a != -1 && b != -1 && c_val != -1 && d == -1) {
                if (a + d != b + c_val) {
                    cout << "No\n";
                    return 0;
                }
            }
        }
    }

    // Ensure all values are non-negative
    for (int r = 1; r <= R; ++r) {
        for (int c = 1; c <= C; ++c) {
            if (grid[r][c] < 0) {
                cout << "No\n";
                return 0;
            }
        }
    }

    cout << "Yes\n";
    return 0;
}
