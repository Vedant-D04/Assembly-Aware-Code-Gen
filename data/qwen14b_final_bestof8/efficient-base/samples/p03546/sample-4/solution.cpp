#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 205;
const int INF = 1e9;

int H, W;
int cost[10][10];
int grid[MAXN][MAXN];

int dp[10];

void dijkstra(int src) {
    fill(dp, dp + 10, INF);
    dp[src] = 0;

    for (int i = 0; i < 10; ++i) {
        int u = -1;
        for (int v = 0; v < 10; ++v) {
            if (!dp[v] && (u == -1 || dp[u] > dp[v])) {
                u = v;
            }
        }

        for (int v = 0; v < 10; ++v) {
            if (cost[u][v] != INF && dp[u] + cost[u][v] < dp[v]) {
                dp[v] = dp[u] + cost[u][v];
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> H >> W;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            cin >> cost[i][j];
        }
    }

    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            cin >> grid[i][j];
        }
    }

    long long totalCost = 0;
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            if (grid[i][j] != -1) {
                dijkstra(grid[i][j]);
                totalCost += dp[1];
            }
        }
    }

    cout << totalCost << '\n';

    return 0;
}
