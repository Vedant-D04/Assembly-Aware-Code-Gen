#include <iostream>
#include <vector>
#include <algorithm>

const int N = 10;
int grid[N][N] = {0};

void apply_ink(int x, int y, int size) {
    for (int dx = -size; dx <= size; ++dx) {
        for (int dy = -size; dy <= size; ++dy) {
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                ++grid[nx][ny];
            }
        }
    }
}

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        int x, y, size;
        sscanf(line.c_str(), "%d,%d,%d", &x, &y, &size);
        apply_ink(x, y, size - 1);
    }

    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            zero_count += (grid[i][j] == 0);
            max_density = std::max(max_density, grid[i][j]);
        }
    }

    std::cout << zero_count << '\n';
    std::cout << max_density << '\n';

    return 0;
}
