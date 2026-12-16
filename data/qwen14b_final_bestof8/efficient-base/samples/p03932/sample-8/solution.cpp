#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int H, W;
    std::cin >> H >> W;

    std::vector<std::vector<int>> grid(H, std::vector<int>(W));
    long long total_souvenirs = 0;

    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            std::cin >> grid[i][j];
            total_souvenirs += grid[i][j];
        }
    }

    std::cout << total_souvenirs << '\n';

    return 0;
}
