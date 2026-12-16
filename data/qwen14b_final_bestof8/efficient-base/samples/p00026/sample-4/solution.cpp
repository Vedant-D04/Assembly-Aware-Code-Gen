#include <iostream>
#include <sstream>
using namespace std;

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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    while (getline(cin, line)) {
        if (line.empty()) break;
        stringstream ss(line);
        int x, y, size;
        char comma;
        ss >> x >> comma >> y >> comma >> size;
        apply_ink(x, y, size);
    }

    int zero_cells = 0;
    int max_density = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (grid[i][j] == 0) ++zero_cells;
            if (grid[i][j] > max_density) max_density = grid[i][j];
        }
    }

    cout << zero_cells << '\n';
    cout << max_density << '\n';

    return 0;
}
