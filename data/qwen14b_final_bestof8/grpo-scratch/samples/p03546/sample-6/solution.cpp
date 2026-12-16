#include <iostream>
#include <vector>
#include <climits>

using namespace std;

int main() {
    int H, W;
    cin >> H >> W;

    vector<vector<int>> cost(10, vector<int>(10));
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            cin >> cost[i][j];
        }
    }

    vector<vector<int>> grid(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> grid[i][j];
        }
    }

    // Floyd-Warshall algorithm to find the shortest path between all pairs of digits
    for (int k = 0; k < 10; ++k) {
        for (int i = 0; i < 10; ++i) {
            for (int j = 0; j < 10; ++j) {
                cost[i][j] = min(cost[i][j], cost[i][k] + cost[k][j]);
            }
        }
    }

    int totalCost = 0;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (grid[i][j] != -1) {
                totalCost += cost[grid[i][j]][1];
            }
        }
    }

    cout << totalCost << endl;

    return 0;
}
