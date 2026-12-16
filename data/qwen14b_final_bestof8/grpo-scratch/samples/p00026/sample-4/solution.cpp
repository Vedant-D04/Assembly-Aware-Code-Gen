#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void apply_ink(vector<vector<int>>& grid, int x, int y, int size) {
    int dx[] = {-1, 0, 1, 0};
    int dy[] = {0, 1, 0, -1};
    
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            int nx = x + i - size / 2;
            int ny = y + j - size / 2;
            if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                grid[nx][ny]++;
            }
        }
    }
}

int main() {
    vector<vector<int>> grid(10, vector<int>(10, 0));
    string input;
    
    while (getline(cin, input)) {
        int x, y, size;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &size);
        apply_ink(grid, x, y, size);
    }
    
    int zero_cells = 0;
    int max_density = 0;
    
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (grid[i][j] == 0) {
                zero_cells++;
            }
            max_density = max(max_density, grid[i][j]);
        }
    }
    
    cout << zero_cells << endl;
    cout << max_density << endl;
    
    return 0;
}
