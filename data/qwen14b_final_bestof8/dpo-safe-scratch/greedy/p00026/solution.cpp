#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int grid[10][10] = {0};
    vector<pair<int, pair<int, int>>> drops;

    string input;
    while (getline(cin, input)) {
        if (input.empty()) break;
        int x, y, s;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &s);
        drops.push_back({s, {x, y}});
    }

    for (const auto& drop : drops) {
        int size = drop.first;
        int x = drop.second.first;
        int y = drop.second.second;

        for (int dx = -size; dx <= size; ++dx) {
            for (int dy = -size; dy <= size; ++dy) {
                int nx = x + dx;
                int ny = y + dy;
                if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                    grid[nx][ny]++;
                }
            }
        }
    }

    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (grid[i][j] == 0) {
                zero_count++;
            }
            max_density = max(max_density, grid[i][j]);
        }
    }

    cout << zero_count << endl;
    cout << max_density << endl;

    return 0;
}
