#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int grid[10][10] = {0};
    int max_density = 0;

    vector<pair<int, pair<int, int>>> drops;
    string line;
    while (getline(cin, line)) {
        int x, y, size;
        sscanf(line.c_str(), "%d,%d,%d", &x, &y, &size);
        drops.emplace_back(size, make_pair(x, y));
    }

    for (const auto& drop : drops) {
        int size = drop.first;
        int cx = drop.second.first;
        int cy = drop.second.second;

        for (int dx = -size; dx <= size; ++dx) {
            for (int dy = -size; dy <= size; ++dy) {
                int nx = cx + dx;
                int ny = cy + dy;
                if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                    grid[nx][ny]++;
                    max_density = max(max_density, grid[nx][ny]);
                }
            }
        }
    }

    int zero_cells = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (grid[i][j] == 0) {
                zero_cells++;
            }
        }
    }

    cout << zero_cells << endl;
    cout << max_density << endl;

    return 0;
}
