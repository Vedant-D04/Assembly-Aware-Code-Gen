#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Define the grid size
const int N = 10;

// Define the ink spread patterns for Small, Medium, and Large sizes
vector<pair<int, int>> smallSpread = {{0, 0}};
vector<pair<int, int>> mediumSpread = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 0}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
vector<pair<int, int>> largeSpread = {{-2, -2}, {-2, -1}, {-2, 0}, {-2, 1}, {-2, 2},
                                     {-1, -2}, {-1, -1}, {-1, 0}, {-1, 1}, {-1, 2},
                                     {0, -2}, {0, -1}, {0, 0}, {0, 1}, {0, 2},
                                     {1, -2}, {1, -1}, {1, 0}, {1, 1}, {1, 2},
                                     {2, -2}, {2, -1}, {2, 0}, {2, 1}, {2, 2}};

int main() {
    // Initialize the grid with zeros
    vector<vector<int>> grid(N, vector<int>(N, 0));

    // Read input until EOF
    string input;
    while (getline(cin, input)) {
        if (input.empty()) break;
        
        // Parse the input
        int x, y, size;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &size);

        // Apply the ink spread based on the size
        const vector<pair<int, int>>& spread = (size == 1) ? smallSpread : (size == 2) ? mediumSpread : largeSpread;
        for (const auto& [dx, dy] : spread) {
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                grid[nx][ny]++;
            }
        }
    }

    // Calculate the number of cells with density 0
    int zeroDensityCells = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (grid[i][j] == 0) {
                zeroDensityCells++;
            }
        }
    }

    // Find the maximum density
    int maxDensity = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            maxDensity = max(maxDensity, grid[i][j]);
        }
    }

    // Output the results
    cout << zeroDensityCells << endl;
    cout << maxDensity << endl;

    return 0;
}
