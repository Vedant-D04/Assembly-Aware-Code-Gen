#include <iostream>
#include <vector>
#include <algorithm>

const int SIZE = 10;

int main() {
    std::vector<std::vector<int>> grid(SIZE, std::vector<int>(SIZE, 0));
    int drops;
    while (std::cin >> drops && drops != 0) {
        int x, y, size;
        std::cin >> x >> y >> size;
        for (int dx = -size; dx <= size; ++dx) {
            for (int dy = -size; dy <= size; ++dy) {
                int nx = x + dx, ny = y + dy;
                if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
                    ++grid[nx][ny];
                }
            }
        }
    }
    int zero_cells = 0, max_density = 0;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (grid[i][j] == 0) {
                ++zero_cells;
            }
            max_density = std::max(max_density, grid[i][j]);
        }
    }
    std::cout << zero_cells << '\n' << max_density << '\n';
    return 0;
}
