#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int N = 10;
int grid[N][N] = {};

void applyInk(int x, int y, int size) {
    int dx[] = {-1, -1, 0, 1, 1, 1, 0, -1};
    int dy[] = {0, 1, 1, 1, 0, -1, -1, -1};
    
    for (int i = 0; i < 8 * size; ++i) {
        int nx = x + dx[i % 8];
        int ny = y + dy[i % 8];
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
            grid[nx][ny]++;
        }
    }
}

int main() {
    string line;
    while (getline(cin, line)) {
        int x, y, s;
        sscanf(line.c_str(), "%d,%d,%d", &x, &y, &s);
        applyInk(x, y, s);
    }

    int zeroCount = 0;
    int maxDensity = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (grid[i][j] == 0) zeroCount++;
            if (grid[i][j] > maxDensity) maxDensity = grid[i][j];
        }
    }

    cout << zeroCount << endl;
    cout << maxDensity << endl;

    return 0;
}
