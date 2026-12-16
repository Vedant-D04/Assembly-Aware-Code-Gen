#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 200 + 5;
int cost[MAXN][MAXN];
int grid[MAXN][MAXN];
int h, w;

int dijkstra(int start) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> dist(10, INT_MAX);
    dist[start] = 0;
    pq.push({0, start});
    
    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();
        
        if (d > dist[u]) continue;
        
        for (int v = 0; v < 10; ++v) {
            if (cost[u][v] + d < dist[v]) {
                dist[v] = cost[u][v] + d;
                pq.push({dist[v], v});
            }
        }
    }
    
    return dist[1];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin >> h >> w;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            cin >> cost[i][j];
        }
    }
    for (int i = 1; i <= h; ++i) {
        for (int j = 1; j <= w; ++j) {
            cin >> grid[i][j];
        }
    }
    
    ll ans = 0;
    for (int i = 1; i <= h; ++i) {
        for (int j = 1; j <= w; ++j) {
            if (grid[i][j] != -1) {
                ans += dijkstra(grid[i][j]);
            }
        }
    }
    
    cout << ans << "\n";
    
    return 0;
}
