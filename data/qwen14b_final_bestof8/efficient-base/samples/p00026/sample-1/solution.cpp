#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int grid[10][10] = {0};
    int max_density = 0;

    auto apply_ink = [](int x, int y, int size, int grid[10][10]) {
        static const int offsets[][2] = {
            {0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1},
            {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
        };
        for (int i = 0; i < size; ++i) {
            int cx = x + offsets[i][0];
            int cy = y + offsets[i][1];
            if (cx >= 0 && cx < 10 && cy >= 0 && cy < 10) {
                grid[cx][cy]++;
            }
        }
    };

    string line;
    while (getline(cin, line)) {
        int x, y, size;
        sscanf(line.c_str(), "%d,%d,%d", &x, &y, &size);
        apply_ink(x, y, size, grid);
    }

    int zero_count = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (grid[i][j] == 0) {
                zero_count++;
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
