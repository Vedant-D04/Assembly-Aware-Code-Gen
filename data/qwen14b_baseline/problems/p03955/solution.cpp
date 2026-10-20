#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<vector<int>> grid(3, vector<int>(N));
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < N; ++j) {
            cin >> grid[i][j];
        }
    }
    
    // Check if the grid can be transformed into the desired configuration
    bool possible = true;
    
    // Check the first column
    for (int i = 0; i < 3; ++i) {
        if (grid[i][0] != i + 3 * 0 - 3) {
            possible = false;
            break;
        }
    }
    
    // Check the rest of the columns
    for (int j = 1; j < N; ++j) {
        if (grid[0][j] != grid[2][N - 1 - j]) || 
            grid[1][j] != grid[1][N - 1 - j] || 
            grid[2][j] != grid[0][N - 1 - j]) {
            possible = false;
            break;
        }
    }
    
    if (possible) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
