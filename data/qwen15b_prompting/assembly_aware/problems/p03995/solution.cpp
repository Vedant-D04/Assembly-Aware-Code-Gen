#include <iostream>
#include <vector>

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
    for (int i = 0; i < R && isValid; ++i) {
        for (int j = 0; j < C && isValid; ++j) {
            if (grid[i][j] == 0) {
                // Check if there are at least two adjacent cells with the same value
                bool hasSameValue = false;
                if (i > 0 && grid[i-1][j] == grid[i][j]) hasSameValue = true;
                if (i < R-1 && grid[i+1][j] == grid[i][j]) hasSameValue = true;
                if (j > 0 && grid[i][j-1] == grid[i][j]) hasSameValue = true;
                if (j < C-1 && grid[i][j+1] == grid[i][j]) hasSameValue = true;

                if (!hasSameValue) {
                    isValid = false;
                    break;
                }
            }
        }
    }

    if (isValid) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
