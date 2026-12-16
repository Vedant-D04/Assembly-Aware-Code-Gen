#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long R, C, N;
    cin >> R >> C >> N;

    vector<vector<long long>> grid(R + 1, vector<long long>(C + 1, -1));

    for(long long i = 0; i < N; ++i) {
        long long r, c, a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }

    for(long long r = 1; r <= R; ++r) {
        for(long long c = 1; c <= C; ++c) {
            if(grid[r][c] == -1) {
                continue;
            }
            long long x = grid[r][c];
            if(r + 1 <= R && grid[r + 1][c] != -1 && grid[r][c + 1] != -1 && grid[r + 1][c + 1] != -1) {
                if(x + grid[r + 1][c + 1] != grid[r][c + 1] + grid[r + 1][c]) {
                    cout << "No\n";
                    return 0;
                }
            } else if(r + 1 <= R && grid[r + 1][c] != -1 && grid[r][c + 1] != -1) {
                grid[r + 1][c + 1] = grid[r][c + 1] + grid[r + 1][c] - x;
            } else if(r + 1 <= R && grid[r + 1][c] != -1 && grid[r + 1][c + 1] != -1) {
                grid[r][c + 1] = x + grid[r + 1][c + 1] - grid[r + 1][c];
            } else if(grid[r][c + 1] != -1 && grid[r + 1][c + 1] != -1) {
                grid[r + 1][c] = x + grid[r][c + 1] - grid[r + 1][c + 1];
            }
        }
    }

    for(long long r = 1; r <= R; ++r) {
        for(long long c = 1; c <= C; ++c) {
            if(grid[r][c] == -1) {
                continue;
            }
            long long x = grid[r][c];
            if(r + 1 <= R && grid[r + 1][c] != -1 && grid[r][c + 1] != -1 && grid[r + 1][c + 1] != -1) {
                if(x + grid[r + 1][c + 1] != grid[r][c + 1] + grid[r + 1][c]) {
                    cout << "No\n";
                    return 0;
                }
            } else if(r + 1 <= R && grid[r + 1][c] != -1 && grid[r][c + 1] != -1) {
                grid[r + 1][c + 1] = grid[r][c + 1] + grid[r + 1][c] - x;
            } else if(r + 1 <= R && grid[r + 1][c] != -1 && grid[r + 1][c + 1] != -1) {
                grid[r][c + 1] = x + grid[r + 1][c + 1] - grid[r + 1][c];
            } else if(grid[r][c + 1] != -1 && grid[r + 1][c + 1] != -1) {
                grid[r + 1][c] = x + grid[r][c + 1] - grid[r + 1][c + 1];
            }
        }
    }

    for(long long r = 1; r <= R; ++r) {
        for(long long c = 1; c <= C; ++c) {
            if(grid[r][c] == -1) {
                continue;
            }
            long long x = grid[r][c];
            if(r + 1 <= R && grid[r + 1][c] != -1 && grid[r][c + 1] != -1 && grid[r + 1][c + 1] != -1) {
                if(x + grid[r + 1][c + 1] != grid[r][c + 1] + grid[r + 1][c]) {
                    cout << "No\n";
                    return 0;
                }
            } else if(r + 1 <= R && grid[r + 1][c] != -1 && grid[r][c + 1] != -1) {
                grid[r + 1][c + 1] = grid[r][c + 1] + grid[r + 1][c] - x;
            } else if(r + 1 <= R && grid[r + 1][c] != -1 && grid[r + 1][c + 1] != -1) {
                grid[r][c + 1] = x + grid[r + 1][c + 1] - grid[r + 1][c];
            } else if(grid[r][c + 1] != -1 && grid[r + 1][c + 1] != -1) {
                grid[r + 1][c] = x + grid[r][c + 1] - grid[r + 1][c + 1];
            }
        }
    }

    cout << "Yes\n";
    return 0;
}
