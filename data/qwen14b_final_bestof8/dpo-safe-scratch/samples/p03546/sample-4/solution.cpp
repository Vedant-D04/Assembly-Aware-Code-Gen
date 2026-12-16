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
    for (int i = 0; i < 10; ++i) {
        dp[i] = INF;
    }
    dp[src] = 0;
    vector<bool> vis(10, false);
    
    for (int i = 0; i < 10; ++i) {
        int u = -1;
        for (int j = 0; j < 10; ++j) {
            if (!vis[j] && (u == -1 || dp[j] < dp[u])) {
                u = j;
            }
        }
        vis[u] = true;
        
        for (int v = 0; v < 10; ++v) {
            dp[v] = min(dp[v], dp[u] + cost[u][v]);
        }
    }
}

int main() {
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
    
    int ans = 0;
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            if (grid[i][j] != -1) {
                dijkstra(grid[i][j]);
                ans += dp[1];
            }
        }
    }
    
    cout << ans << endl;
    
    return 0;
}
