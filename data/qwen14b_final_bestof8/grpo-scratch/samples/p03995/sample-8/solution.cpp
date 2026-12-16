#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    long long R, C, N;
    cin >> R >> C >> N;

    vector<vector<long long>> grid(R + 1, vector<long long>(C + 1, -1));
    unordered_map<long long, unordered_map<long long, long long>> sums;

    for (long long i = 0; i < N; ++i) {
        long long r, c, a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }

    for (long long r = 1; r <= R; ++r) {
        for (long long c = 1; c <= C; ++c) {
            if (grid[r][c] == -1) continue;
            if (r > 1 && grid[r-1][c] != -1 && sums[r-1][c].count(c+1) == 0) {
                if (sums[r][c].count(c-1) == 0) {
                    sums[r][c][c-1] = grid[r][c] + grid[r-1][c];
                } else if (sums[r][c][c-1] != grid[r][c] + grid[r-1][c]) {
                    cout << "No" << endl;
                    return 0;
                }
                if (sums[r-1][c].count(c+1) == 0) {
                    sums[r-1][c][c+1] = grid[r][c] + grid[r-1][c];
                } else if (sums[r-1][c][c+1] != grid[r][c] + grid[r-1][c]) {
                    cout << "No" << endl;
                    return 0;
                }
            }
            if (c > 1 && grid[r][c-1] != -1 && sums[r][c-1].count(r+1) == 0) {
                if (sums[r][c].count(r-1) == 0) {
                    sums[r][c][r-1] = grid[r][c] + grid[r][c-1];
                } else if (sums[r][c][r-1] != grid[r][c] + grid[r][c-1]) {
                    cout << "No" << endl;
                    return 0;
                }
                if (sums[r][c-1].count(r+1) == 0) {
                    sums[r][c-1][r+1] = grid[r][c] + grid[r][c-1];
                } else if (sums[r][c-1][r+1] != grid[r][c] + grid[r][c-1]) {
                    cout << "No" << endl;
                    return 0;
                }
            }
        }
    }

    cout << "Yes" << endl;
    return 0;
}
