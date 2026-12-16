#include <cstdio>
#include <algorithm>

const int N = 10;
int grid[N][N] = {0};
int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

void apply_ink(int x, int y, int size) {
    for (int i = 0; i < 8; ++i) {
        int nx = x + dx[i] * (size - 1);
        int ny = y + dy[i] * (size - 1);
        if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
            ++grid[nx][ny];
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int x, y, size;
    while (std::scanf("%d,%d,%d", &x, &y, &size) == 3) {
        apply_ink(x, y, size);
    }

    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (grid[i][j] == 0) {
                ++zero_count;
            }
            max_density = std::max(max_density, grid[i][j]);
        }
    }

    std::printf("%d\n%d\n", zero_count, max_density);
    return 0;
}
