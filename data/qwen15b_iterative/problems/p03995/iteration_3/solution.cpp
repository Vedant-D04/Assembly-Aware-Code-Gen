#include <iostream>
#include <vector>
#include <numeric>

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

    // Calculate the total sum of all elements in the grid
    long long totalSum = accumulate(grid.begin(), grid.end(), 0LL);

    // Check if the grid satisfies the conditions
    bool isValid = true;
    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            if (grid[i][j] == 0) {
                // If there's an empty cell, calculate the sum of its neighbors
                long long neighborSum = 0;
                if (i > 0) neighborSum += grid[i-1][j];
                if (i < R-1) neighborSum += grid[i+1][j];
                if (j > 0) neighborSum += grid[i][j-1];
                if (j < C-1) neighborSum += grid[i][j+1];

                // Check if the sum of the empty cell and its neighbors equals the total sum minus the sum of the other cells
                if (neighborSum != totalSum - grid[i][j]) {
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
