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

    auto check = [&](int r, int c) {
        if (grid[r][c] == -1) return true;
        ll sum1 = grid[r-1][c-1] + grid[r+1][c+1];
        ll sum2 = grid[r-1][c+1] + grid[r+1][c-1];
        if (sum1 != -2 && sum2 != -2 && sum1 != sum2) return false;
        return true;
    };

    auto fill = [&](int r, int c) {
        if (grid[r][c] != -1) return;
        if (grid[r-1][c-1] != -1 && grid[r+1][c+1] != -1) {
            grid[r][c] = grid[r-1][c-1] + grid[r+1][c+1];
        } else if (grid[r-1][c+1] != -1 && grid[r+1][c-1] != -1) {
            grid[r][c] = grid[r-1][c+1] + grid[r+1][c-1];
        }
    };

    for (int r = 1; r <= R; ++r) {
        for (int c = 1; c <= C; ++c) {
            if (!check(r, c)) {
                cout << "No\n";
                return 0;
            }
        }
    }

    for (int r = 1; r <= R; ++r) {
        for (int c = 1; c <= C; ++c) {
            fill(r, c);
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

    cout << "Yes\n";
    return 0;
}
