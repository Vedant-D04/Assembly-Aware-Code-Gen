#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
vector<int> adj[MAXN];
int color[MAXN];

void bfs(int start, int dist, int col) {
    queue<pair<int, int>> q;
    vector<bool> visited(MAXN, false);
    q.push({start, 0});
    visited[start] = true;
    
    while (!q.empty()) {
        int node = q.front().first;
        int d = q.front().second;
        q.pop();
        
        if (d > dist) break;
        color[node] = col;
        
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push({neighbor, d + 1});
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    
    int Q;
    cin >> Q;
    
    for (int i = 0; i < Q; ++i) {
        int v, d, c;
        cin >> v >> d >> c;
        bfs(v, d, c);
    }
    
    for (int i = 1; i <= N; ++i) {
        cout << color[i] << "\n";
    }
    
    return 0;
}
