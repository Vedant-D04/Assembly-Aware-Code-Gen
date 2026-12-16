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
        istringstream iss(line);
        iss >> x >> comma >> y >> comma >> s;

        int dx[] = {-1, 0, 1, 0, -1, -1, 1, 1};
        int dy[] = {0, 1, 0, -1, -1, 1, -1, 1};

        for (int i = 0; i < 8; ++i) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                grid[nx][ny] += s;
            }
        }
        grid[x][y] += s;
    }

    int zero_cells = 0;
    int max_density = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (grid[i][j] == 0) ++zero_cells;
            if (grid[i][j] > max_density) max_density = grid[i][j];
        }
    }

    cout << zero_cells << '\n';
    cout << max_density << '\n';

    return 0;
}
