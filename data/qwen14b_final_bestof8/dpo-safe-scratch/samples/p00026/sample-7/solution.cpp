#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int N = 10;
int grid[N][N] = {0};
int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

void applyInk(int x, int y, int size) {
    for (int i = -size; i <= size; ++i) {
        for (int j = -size; j <= size; ++j) {
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                grid[nx][ny]++;
            }
        }
    }
}

int main() {
    string line;
    while (getline(cin, line)) {
        int x, y, size;
        sscanf(line.c_str(), "%d,%d,%d", &x, &y, &size);
        applyInk(x, y, size);
    }

    int zeroCount = 0;
    int maxDensity = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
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
