#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int H, W;
    cin >> H >> W;

    vector<vector<int>> grid(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> grid[i][j];
        }
    }

    // Calculate the total number of souvenirs
    int totalSouvenirs = 0;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            totalSouvenirs += grid[i][j];
        }
    }

    // Calculate the maximum number of souvenirs that can be bought with the given moves
    int maxSouvenirs = 0;
    for (int i = 0; i < H - 1; ++i) {
        maxSouvenirs += grid[i][0]; // Move left
    }
    for (int j = 0; j < W - 1; ++j) {
        maxSouvenirs += grid[H - 1][j]; // Move up
    }
    for (int i = 1; i < H; ++i) {
        maxSouvenirs += grid[i][W - 1]; // Move right
    }
    for (int j = 1; j < W; ++j) {
        maxSouvenirs += grid[0][j]; // Move down
    }

    cout << maxSouvenirs << endl;

    return 0;
}
