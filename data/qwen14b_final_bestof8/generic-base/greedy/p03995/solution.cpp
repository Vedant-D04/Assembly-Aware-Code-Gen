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

    for (int r = 1; r <= R; ++r) {
        for (int c = 1; c <= C; ++c) {
            if (grid[r][c] == -1) {
                int sum1 = grid[r-1][c-1] + grid[r+1][c+1];
                int sum2 = grid[r-1][c+1] + grid[r+1][c-1];

                if (sum1 != -2 && sum2 != -2) {
                    if (sum1 != sum2) {
                        cout << "No\n";
                        return 0;
                    }
                } else if (sum1 != -2) {
                    grid[r][c] = sum1 - grid[r-1][c+1];
                } else if (sum2 != -2) {
                    grid[r][c] = sum2 - grid[r-1][c-1];
                } else {
                    grid[r][c] = 0;
                }

                if (grid[r][c] < 0) {
                    cout << "No\n";
                    return 0;
                }
            }
        }
    }

    cout << "Yes\n";
    return 0;
}
