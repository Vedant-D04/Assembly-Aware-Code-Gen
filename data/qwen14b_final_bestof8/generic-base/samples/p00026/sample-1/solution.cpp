#include <iostream>
#include <vector>
#include <algorithm>

struct Drop {
    int x, y, size;
};

void applyDrop(std::vector<std::vector<int>>& grid, const Drop& drop) {
    int dx[] = {-1, 0, 1, 0};
    int dy[] = {0, 1, 0, -1};
    for (int i = 0; i < drop.size; ++i) {
        for (int j = 0; j < drop.size; ++j) {
            int nx = drop.x + dx[i] - 1 + j;
            int ny = drop.y + dy[j] - 1 + i;
            if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                grid[nx][ny]++;
            }
        }
    }
}

int main() {
    std::vector<std::vector<int>> grid(10, std::vector<int>(10, 0));
    std::vector<Drop> drops;

    std::string input;
    while (std::getline(std::cin, input)) {
        Drop drop;
        sscanf(input.c_str(), "%d,%d,%d", &drop.x, &drop.y, &drop.size);
        drops.push_back(drop);
    }

    for (const auto& drop : drops) {
        applyDrop(grid, drop);
    }

    int zeroCount = 0;
    int maxDensity = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (grid[i][j] == 0) {
                zeroCount++;
            }
            maxDensity = std::max(maxDensity, grid[i][j]);
        }
    }

    std::cout << zeroCount << std::endl;
    std::cout << maxDensity << std::endl;

    return 0;
}
