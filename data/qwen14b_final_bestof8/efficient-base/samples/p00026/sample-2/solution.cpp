#include <iostream>
#include <cstdio>

using namespace std;

const int N = 10;
int grid[N][N] = {0};

void apply_ink(int x, int y, int size) {
    for (int dx = -size + 1; dx <= size - 1; ++dx) {
        for (int dy = -size + 1; dy <= size - 1; ++dy) {
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                ++grid[nx][ny];
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, y, s;
    while (cin >> x >> y >> s) {
        apply_ink(x, y, s);
    }

    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (grid[i][j] == 0) {
                ++zero_count;
            }
            if (grid[i][j] > max_density) {
                max_density = grid[i][j];
            }
        }
    }

    cout << zero_count << '\n';
    cout << max_density << '\n';

    return 0;
}
