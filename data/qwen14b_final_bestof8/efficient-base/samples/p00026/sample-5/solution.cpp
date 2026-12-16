#include <iostream>
#include <vector>
using namespace std;

const int N = 10;
int grid[N][N];

void apply_ink(int x, int y, int size) {
    int dx[] = {-1, -1, 0, 1, 1, 1, 0, -1};
    int dy[] = {0, 1, 1, 1, 0, -1, -1, -1};
    int range = size == 1 ? 1 : (size == 2 ? 2 : 3);
    
    for (int i = -range; i <= range; ++i) {
        for (int j = -range; j <= range; ++j) {
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                grid[nx][ny]++;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    while (getline(cin, line)) {
        int x, y, s;
        sscanf(line.c_str(), "%d,%d,%d", &x, &y, &s);
        apply_ink(x, y, s);
    }

    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (grid[i][j] == 0) ++zero_count;
            if (grid[i][j] > max_density) max_density = grid[i][j];
        }
    }

    cout << zero_count << '\n';
    cout << max_density << '\n';

    return 0;
}
