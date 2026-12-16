#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C, N;
    cin >> R >> C >> N;

    vector<vector<ll>> grid(R + 1, vector<ll>(C + 1, -1));
    for (int i = 0; i < N; ++i) {
        int r, c;
        ll a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }

    bool possible = true;
    for (int r = 1; r <= R - 1 && possible; ++r) {
        for (int c = 1; c <= C - 1 && possible; ++c) {
            ll diff1 = (grid[r][c] == -1 ? 0 : grid[r][c]) - (grid[r + 1][c + 1] == -1 ? 0 : grid[r + 1][c + 1]);
            ll diff2 = (grid[r][c + 1] == -1 ? 0 : grid[r][c + 1]) - (grid[r + 1][c] == -1 ? 0 : grid[r + 1][c]);

            if (diff1 != diff2) {
                possible = false;
            }
        }
    }

    cout << (possible ? "Yes" : "No") << "\n";
    return 0;
}
