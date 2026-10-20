#include <iostream>
#include <vector>

using namespace std;

const int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

void dfs(vector<vector<int>>& grid, int x, int y) {
    int n = grid.size();
    int m = grid[0].size();
    grid[x][y] = 0; // Mark the current land as visited
    for (int i = 0; i < 8; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (nx >= 0 && nx < n && ny >= 0 && ny < m && grid[nx][ny] == 1) {
            dfs(grid, nx, ny);
        }
    }
}

int countIslands(vector<vector<int>>& grid) {
    int n = grid.size();
    if (n == 0) return 0;
    int m = grid[0].size();
    int islandCount = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] == 1) {
                ++islandCount;
                dfs(grid, i, j);
            }
        }
    }
    return islandCount;
}

int main() {
    int w, h;
    while (cin >> w >> h) {
        if (w == 0 && h == 0) break;
        vector<vector<int>> grid(h, vector<int>(w));
        for (int i = 0; i < h; ++i) {
            for (int j = 0; j < w; ++j) {
                cin >> grid[i][j];
            }
        }
        cout << countIslands(grid) << endl;
    }
    return 0;
}
