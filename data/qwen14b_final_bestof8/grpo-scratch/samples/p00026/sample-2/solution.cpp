#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int grid[10][10] = {0}; // Initialize the grid with 0 density

    string input;
    while (getline(cin, input)) {
        if (input.empty()) break;

        int x, y, size;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &size);

        // Apply the ink drop based on its size
        switch (size) {
            case 1: // Small ink
                grid[x][y]++;
                break;
            case 2: // Medium ink
                for (int dx = -1; dx <= 1; ++dx) {
                    for (int dy = -1; dy <= 1; ++dy) {
                        if (x + dx >= 0 && x + dx < 10 && y + dy >= 0 && y + dy < 10) {
                            grid[x + dx][y + dy]++;
                        }
                    }
                }
                break;
            case 3: // Large ink
                for (int dx = -2; dx <= 2; ++dx) {
                    for (int dy = -2; dy <= 2; ++dy) {
                        if (x + dx >= 0 && x + dx < 10 && y + dy >= 0 && y + dy < 10) {
                            grid[x + dx][y + dy]++;
                        }
                    }
                }
                break;
        }
    }

    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (grid[i][j] == 0) {
                zero_count++;
            }
            max_density = max(max_density, grid[i][j]);
        }
    }

    cout << zero_count << endl;
    cout << max_density << endl;

    return 0;
}
