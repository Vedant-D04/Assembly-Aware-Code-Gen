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

    for (int i = 0; i < N; ++i) {
        int r, c;
        ll a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }

    for (int r = 1; r <= R; ++r) {
        for (int c = 1; c <= C; ++c) {
            if (grid[r][c] == LLONG_MIN) {
                grid[r][c] = (grid[r-1][c-1] + grid[r][c+1] - grid[r-1][c+1] - grid[r+1][c-1]) / 2;
            }
        }
    }

    for (int r = 1; r <= R; ++r) {
        for (int c = 1; c <= C; ++c) {
            if (grid[r][c] < 0) {
                cout << "No\n";
                return 0;
            }
        }
    }

    for (int r = 1; r <= R - 1; ++r) {
        for (int c = 1; c <= C - 1; ++c) {
            if (grid[r][c] + grid[r+1][c+1] != grid[r][c+1] + grid[r+1][c]) {
                cout << "No\n";
                return 0;
            }
        }
    }

    cout << "Yes\n";
    return 0;
}
