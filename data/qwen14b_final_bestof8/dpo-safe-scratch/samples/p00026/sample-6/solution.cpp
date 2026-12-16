#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    vector<vector<int>> grid(10, vector<int>(10, 0));
    
    string input;
    while (getline(cin, input)) {
        if (input.empty()) break;
        
        int x, y, size;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &size);
        
        // Large ink spread
        if (size == 3) {
            for (int i = max(0, x-1); i <= min(9, x+1); ++i) {
                for (int j = max(0, y-1); j <= min(9, y+1); ++j) {
                    grid[i][j]++;
                }
            }
        }
        // Medium ink spread
        else if (size == 2) {
            for (int i = max(0, x-1); i <= min(9, x+1); ++i) {
                for (int j = max(0, y-1); j <= min(9, y+1); ++j) {
                    if (abs(i-x) + abs(j-y) <= 1) {
                        grid[i][j]++;
                    }
                }
            }
        }
        // Small ink spread
        else if (size == 1) {
            grid[x][y]++;
        }
    }
    
    int zero_count = 0;
    int max_density = 0;
    for (const auto& row : grid) {
        for (int val : row) {
            if (val == 0) zero_count++;
            max_density = max(max_density, val);
        }
    }
    
    cout << zero_count << endl;
    cout << max_density << endl;
    
    return 0;
}
