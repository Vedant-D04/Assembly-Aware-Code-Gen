#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int N = 10;
    int grid[N][N] = {0};
    int max_density = 0;

    auto apply_ink = [&](int x, int y, int size) {
        static constexpr int dx[] = {-1, 0, 1, 0};
        static constexpr int dy[] = {0, 1, 0, -1};
        for (int i = max(0, x - size); i <= min(N - 1, x + size); ++i) {
            for (int j = max(0, y - size); j <= min(N - 1, y + size); ++j) {
                int dist = abs(x - i) + abs(y - j);
                if (dist <= size) {
                    grid[i][j]++;
                    max_density = max(max_density, grid[i][j]);
                }
            }
        }
    };

    string line;
    while (getline(cin, line)) {
        int x, y, size;
        sscanf(line.c_str(), "%d,%d,%d", &x, &y, &size);
        apply_ink(x, y, size - 1);
    }

    int zero_cells = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (grid[i][j] == 0) {
                zero_cells++;
            }
        }
    }

    cout << zero_cells << '\n';
    cout << max_density << '\n';

    return 0;
}
