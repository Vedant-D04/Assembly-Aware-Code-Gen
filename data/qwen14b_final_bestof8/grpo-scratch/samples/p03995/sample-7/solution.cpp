#include <iostream>
#include <vector>
#include <unordered_map>
#include <tuple>

using namespace std;

int main() {
    int R, C, N;
    cin >> R >> C >> N;

    // Sparse representation of the grid
    unordered_map<int, unordered_map<int, long long>> grid;

    for (int i = 0; i < N; ++i) {
        int r, c;
        long long a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }

    // Check initial conditions
    for (int r = 1; r <= R - 1; ++r) {
        for (int c = 1; c <= C - 1; ++c) {
            long long tl = grid.count(r) && grid[r].count(c) ? grid[r][c] : 0;
            long long tr = grid.count(r) && grid[r].count(c + 1) ? grid[r][c + 1] : 0;
            long long bl = grid.count(r + 1) && grid[r + 1].count(c) ? grid[r + 1][c] : 0;
            long long br = grid.count(r + 1) && grid[r + 1].count(c + 1) ? grid[r + 1][c + 1] : 0;

            if (tl * br != tr * bl) {
                cout << "No" << endl;
                return 0;
            }
        }
    }

    // Fill the grid
    for (int r = 1; r <= R; ++r) {
        for (int c = 1; c <= C; ++c) {
            if (!grid[r].count(c)) {
                long long tl = grid.count(r - 1) && grid[r - 1].count(c - 1) ? grid[r - 1][c - 1] : 0;
                long long tr = grid.count(r - 1) && grid[r - 1].count(c) ? grid[r - 1][c] : 0;
                long long bl = grid.count(r) && grid[r].count(c - 1) ? grid[r][c - 1] : 0;

                if (tl || tr || bl) {
                    long long target = (tl + tr + bl) / 2;
                    grid[r][c] = target;
                } else {
                    grid[r][c] = 0;
                }
            }
        }
    }

    // Verify the solution
    for (int r = 1; r <= R - 1; ++r) {
        for (int c = 1; c <= C - 1; ++c) {
            long long tl = grid[r][c];
            long long tr = grid[r][c + 1];
            long long bl = grid[r + 1][c];
            long long br = grid[r + 1][c + 1];

            if (tl + br != tr + bl) {
                cout << "No" << endl;
                return 0;
            }
        }
    }

    cout << "Yes" << endl;
    return 0;
}
