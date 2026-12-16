#include <iostream>
#include <vector>

using namespace std;

const int N = 10;
int density[N][N];
bool visited[N][N];

void dfs(int x, int y, int size) {
    if (x < 0 || x >= N || y < 0 || y >= N || visited[x][y] || density[x][y] != 0)
        return;
    visited[x][y] = true;
    density[x][y]++;
    switch (size) {
        case 1:
            dfs(x + 1, y, 1);
            dfs(x - 1, y, 1);
            dfs(x, y + 1, 1);
            dfs(x, y - 1, 1);
            break;
        case 2:
            dfs(x + 1, y, 2);
            dfs(x - 1, y, 2);
            dfs(x, y + 1, 2);
            dfs(x, y - 1, 2);
            dfs(x + 1, y + 1, 2);
            dfs(x + 1, y - 1, 2);
            dfs(x - 1, y + 1, 2);
            dfs(x - 1, y - 1, 2);
            break;
        case 3:
            dfs(x + 1, y, 3);
            dfs(x - 1, y, 3);
            dfs(x, y + 1, 3);
            dfs(x, y - 1, 3);
            dfs(x + 1, y + 1, 3);
            dfs(x + 1, y - 1, 3);
            dfs(x - 1, y + 1, 3);
            dfs(x - 1, y - 1, 3);
            break;
    }
}

int main() {
    int n;
    cin >> n;
    vector<pair<int, pair<int, int>>> drops(n);

    for (int i = 0; i < n; ++i) {
        cin >> drops[i].first >> drops[i].second.first >> drops[i].second.second;
        drops[i].second.second++;
    }

    memset(density, 0, sizeof(density));
    memset(visited, false, sizeof(visited));

    for (auto& drop : drops) {
        dfs(drop.first, drop.second.first, drop.second.second);
    }

    int zeroCount = 0;
    int maxDensity = 0;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (density[i][j] == 0)
                zeroCount++;
            maxDensity = max(maxDensity, density[i][j]);
        }
    }

    cout << zeroCount << endl;
    cout << maxDensity << endl;

    return 0;
}
