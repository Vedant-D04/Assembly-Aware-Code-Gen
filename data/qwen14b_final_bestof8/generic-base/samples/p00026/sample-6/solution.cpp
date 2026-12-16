#include <iostream>
#include <vector>
#include <array>
#include <algorithm>

using namespace std;

const int N = 10;
int grid[N][N] = {};

void apply_ink(int x, int y, int size) {
    static const array<array<int, 2>, 9> offsets[] = {
        {{0, 0}},
        {{-1, 0}, {0, -1}, {0, 0}, {0, 1}, {1, 0}},
        {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 0}, {0, 1}, {1, -1}, {1, 0}, {1, 1}}
    };
    const auto& offset = offsets[size - 1];
    for (auto [dx, dy] : offset) {
        int nx = x + dx, ny = y + dy;
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
            ++grid[nx][ny];
        }
    }
}

int main() {
    string line;
    while (getline(cin, line)) {
        if (line.empty()) break;
        int x, y, s;
        sscanf(line.c_str(), "%d,%d,%d", &x, &y, &s);
        apply_ink(x, y, s);
    }

    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (grid[i][j] == 0) ++zero_count;
            max_density = max(max_density, grid[i][j]);
        }
    }

    cout << zero_count << '\n' << max_density << '\n';
    return 0;
}
