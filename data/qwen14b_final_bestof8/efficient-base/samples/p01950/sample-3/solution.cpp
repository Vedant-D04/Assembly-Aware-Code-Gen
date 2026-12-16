#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 100005;

vector<int> adj[MAXN];
int visited[MAXN];
int parent[MAXN];
int level[MAXN];

void bfs(int n, int start) {
    queue<int> q;
    q.push(start);
    visited[start] = 1;
    level[start] = 0;
    
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        
        for (int u : adj[v]) {
            if (!visited[u]) {
                visited[u] = 1;
                parent[u] = v;
                level[u] = level[v] + 1;
                q.push(u);
            }
        }
    }
}

bool detectCycle(int n, int start) {
    vector<bool> visited(n + 1, false);
    vector<bool> recStack(n + 1, false);
    
    function<bool(int)> dfs = [&](int v) -> bool {
        if (!visited[v]) {
            visited[v] = true;
            recStack[v] = true;
            
            for (int u : adj[v]) {
                if (!visited[u] && dfs(u))
                    return true;
                else if (recStack[u])
                    return true;
            }
        }
        recStack[v] = false;
        return false;
    };
    
    return dfs(start);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    if (detectCycle(n, 1)) {
        cout << "-1\n";
        return 0;
    }
    
    bfs(n, 1);
    
    int maxLevel = 0;
    for (int i = 1; i <= n; ++i) {
        maxLevel = max(maxLevel, level[i]);
    }
    
    cout << maxLevel << "\n";
    
    return 0;
}
