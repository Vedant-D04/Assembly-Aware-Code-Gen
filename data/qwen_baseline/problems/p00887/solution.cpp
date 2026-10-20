#include <iostream>
#include <vector>

int main() {
    int m, n, d;
    while (std::cin >> m >> n >> d && m != 0) {
        std::vector<std::vector<int>> grid(n, std::vector<int>(m));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                std::cin >> grid[i][j];
            }
        }

        bool can_turn_off = true;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (grid[i][j] == 1) {
                    can_turn_off = false;
                    break;
                }
            }
            if (!can_turn_off) break;
        }

        std::cout << (can_turn_off ? 1 : 0) << '\n';
    }
    return 0;
}
