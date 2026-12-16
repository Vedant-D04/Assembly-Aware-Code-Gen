#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C;
    cin >> R >> C;
    int N;
    cin >> N;

    vector<vector<ll>> grid(R + 1, vector<ll>(C + 1, LLONG_MIN));
    vector<vector<int>> seen(R + 1, vector<int>(C + 1, 0));

    for (int i = 0; i < N; ++i) {
        int r, c;
        ll a;
        cin >> r >> c >> a;
        grid[r][c] = a;
        seen[r][c] = 1;
    }

    for (int r = 1; r <= R - 1; ++r) {
        for (int c = 1; c <= C - 1; ++c) {
            ll tl = grid[r][c];
            ll tr = grid[r][c + 1];
            ll bl = grid[r + 1][c];
            ll br = grid[r + 1][c + 1];

            if (tl == LLONG_MIN && tr == LLONG_MIN && bl == LLONG_MIN && br == LLONG_MIN) continue;

            if (tl != LLONG_MIN && tr != LLONG_MIN && bl != LLONG_MIN && br == LLONG_MIN) {
                br = tl + tr - bl;
            } else if (tl != LLONG_MIN && tr != LLONG_MIN && br != LLONG_MIN && bl == LLONG_MIN) {
                bl = tl + br - tr;
            } else if (tl != LLONG_MIN && bl != LLONG_MIN && br != LLONG_MIN && tr == LLONG_MIN) {
                tr = bl + br - tl;
            } else if (tr != LLONG_MIN && bl != LLONG_MIN && br != LLONG_MIN && tl == LLONG_MIN) {
                tl = tr + bl - br;
            } else if (tl != LLONG_MIN && tr != LLONG_MIN && bl != LLONG_MIN && br != LLONG_MIN) {
                if (tl + br != tr + bl) {
                    cout << "No\n";
                    return 0;
                }
            }
        }
    }

    for (int r = 1; r <= R; ++r) {
        for (int c = 1; c <= C; ++c) {
            if (grid[r][c] == LLONG_MIN) {
                grid[r][c] = 0;
            }
            if (grid[r][c] < 0) {
                cout << "No\n";
                return 0;
            }
        }
    }

    cout << "Yes\n";
    return 0;
}
