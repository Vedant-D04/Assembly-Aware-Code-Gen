#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int R, C, N;
    cin >> R >> C >> N;

    vector<vector<int>> grid(R + 1, vector<int>(C + 1, -1));
    unordered_map<int, int> row_sum;
    unordered_map<int, int> col_sum;

    for (int i = 0; i < N; ++i) {
        int r, c, a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }

    bool possible = true;

    for (int r = 1; r <= R && possible; ++r) {
        for (int c = 1; c <= C && possible; ++c) {
            if (grid[r][c] == -1) {
                if ((grid[r-1][c-1] != -1 && grid[r+1][c+1] != -1 && grid[r-1][c-1] + grid[r+1][c+1] != grid[r-1][c+1] + grid[r+1][c-1]) ||
                    (grid[r-1][c] != -1 && grid[r+1][c] != -1 && grid[r-1][c] + grid[r+1][c] != grid[r][c-1] + grid[r][c+1]) ||
                    (grid[r][c-1] != -1 && grid[r][c+1] != -1 && grid[r][c-1] + grid[r][c+1] != grid[r-1][c] + grid[r+1][c])) {
                    possible = false;
                }
            } else {
                if (grid[r-1][c-1] != -1 && grid[r+1][c+1] != -1 && grid[r-1][c-1] + grid[r+1][c+1] != grid[r-1][c+1] + grid[r+1][c-1]) {
                    possible = false;
                }
            }
        }
    }

    cout << (possible ? "Yes" : "No") << endl;
    return 0;
}
