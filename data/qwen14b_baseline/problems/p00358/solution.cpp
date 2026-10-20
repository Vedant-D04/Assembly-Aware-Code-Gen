#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int H, N;
    cin >> H >> N;

    vector<vector<bool>> grid(4, vector<bool>(H, false));

    for (int i = 0; i < N; ++i) {
        int x, y;
        cin >> x >> y;
        grid[x][y] = true;
    }

    int max_cargo = 0;

    for (int y = 0; y <= H - 2; ++y) {
        for (int x = 0; x <= 2; ++x) {
            if (!grid[x][y] && !grid[x][y + 1] && !grid[x + 1][y] && !grid[x + 1][y + 1]) {
                ++max_cargo;
                grid[x][y] = true;
                grid[x][y + 1] = true;
                grid[x + 1][y] = true;
                grid[x + 1][y + 1] = true;
            }
        }
    }

    cout << max_cargo << endl;

    return 0;
}
