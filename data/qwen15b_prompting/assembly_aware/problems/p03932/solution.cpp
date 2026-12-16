#include <iostream>
#include <vector>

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

    // Calculate the maximum number of souvenirs they can get
    int maxSouvenirs = 0;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (grid[i][j] > 0) {
                maxSouvenirs += grid[i][j];
            }
        }
    }

    cout << maxSouvenirs << endl;

    return 0;
}
