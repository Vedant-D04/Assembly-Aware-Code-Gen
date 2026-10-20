#include <iostream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

struct State {
    int x, y;
    char dir;
    string path;
};

bool isValid(int x, int y, int H, int W, const vector<string>& grid) {
    return x >= 0 && x < H && y >= 0 && y < W && grid[x][y] == 'o';
}

string solve(int H, int W, const vector<string>& grid) {
    queue<State> q;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (grid[i][j] != 'o') {
                q.push({i, j, grid[i][j], ""});
            }
        }
    }

    while (!q.empty()) {
        State current = q.front();
        q.pop();

        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        char dirs[] = {'U', 'D', 'L', 'R'};

        for (int d = 0; d < 4; ++d) {
            int nx = current.x + dx[d];
            int ny = current.y + dy[d];

            if (isValid(nx, ny, H, W, grid)) {
                State next = {nx, ny, dirs[d], current.path + dirs[d]};
                q.push(next);
            }
        }
    }

    return "";
}

int main() {
    int H, W;
    cin >> H >> W;
    vector<string> grid(H);
    for (int i = 0; i < H; ++i) {
        cin >> grid[i];
    }

    string result = solve(H, W, grid);
    cout << result << endl;

    return 0;
}
