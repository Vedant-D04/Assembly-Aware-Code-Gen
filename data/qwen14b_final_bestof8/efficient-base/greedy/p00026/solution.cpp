#include <iostream>
#include <sstream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int grid[10][10] = {0};
    string line;
    while (getline(cin, line)) {
        if (line.empty()) break;
        int x, y, s;
        char comma;
        stringstream ss(line);
        ss >> x >> comma >> y >> comma >> s;
        for (int dx = -s; dx <= s; ++dx) {
            for (int dy = -s; dy <= s; ++dy) {
                int nx = x + dx, ny = y + dy;
                if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                    ++grid[nx][ny];
                }
            }
        }
    }

    int zero_count = 0, max_density = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (grid[i][j] == 0) ++zero_count;
            if (grid[i][j] > max_density) max_density = grid[i][j];
        }
    }

    cout << zero_count << '\n';
    cout << max_density << '\n';

    return 0;
}
