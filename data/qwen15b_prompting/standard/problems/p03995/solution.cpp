#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int R, C;
    cin >> R >> C;
    int N;
    cin >> N;

    vector<vector<int>> grid(R, vector<int>(C));
    for (int i = 0; i < N; ++i) {
        int r, c, a;
        cin >> r >> c >> a;
        grid[r-1][c-1] = a;
    }

    // Check if the grid satisfies the conditions
    bool isValid = true;
    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            if (grid[i][j] == 0) {
                // If there's an empty cell, check the conditions
                if (!isValid) break;
                if (i > 0 && grid[i-1][j] + grid[i+1][j] != grid[i][j]) {
                    isValid = false;
                    break;
                }
                if (j > 0 && grid[i][j-1] + grid[i][j+1] != grid[i][j]) {
                    isValid = false;
                    break;
                }
            }
        }
        if (!isValid) break;
    }

    cout << (isValid ? "Yes" : "No") << endl;

    return 0;
}
