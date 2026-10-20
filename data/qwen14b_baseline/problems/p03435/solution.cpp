#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<vector<int>> grid(3, vector<int>(3));
    
    // Read the grid
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            cin >> grid[i][j];
        }
    }
    
    // Check if the grid can be represented as a_i + b_j
    int a1 = grid[0][0];
    int b1 = grid[0][1] - a1;
    int b2 = grid[0][2] - a1;
    
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (grid[i][j] != (a1 + (b1 + (j - 1) * (b2 - b1)) / 2)) {
                cout << "No" << endl;
                return 0;
            }
        }
    }
    
    cout << "Yes" << endl;
    return 0;
}
