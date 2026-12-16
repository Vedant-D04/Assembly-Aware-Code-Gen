#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int GRID_SIZE = 10;

// Define the impact area for each ink size
void applyInk(int x, int y, int size, vector<vector<int>>& grid) {
    for (int dx = -size; dx <= size; ++dx) {
        for (int dy = -size; dy <= size; ++dy) {
            int nx = x + dx;
            int ny = y + dy;
            // Check if the new position is within the grid
            if (nx >= 0 && nx < GRID_SIZE && ny >= 0 && ny < GRID_SIZE) {
                grid[nx][ny]++;
            }
        }
    }
}

int main() {
    vector<vector<int>> grid(GRID_SIZE, vector<int>(GRID_SIZE, 0));
    string input;

    while (getline(cin, input)) {
        // Parse the input
        int x, y, size;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &size);
        // Apply the ink to the grid
        applyInk(x, y, size, grid);
    }

    int zeroCount = 0;
    int maxDensity = 0;

    // Count the number of cells with density 0 and find the maximum density
    for (int i = 0; i < GRID_SIZE; ++i) {
        for (int j = 0; j < GRID_SIZE; ++j) {
            if (grid[i][j] == 0) {
                zeroCount++;
            }
            maxDensity = max(maxDensity, grid[i][j]);
        }
    }

    cout << zeroCount << endl;
    cout << maxDensity << endl;

    return 0;
}
