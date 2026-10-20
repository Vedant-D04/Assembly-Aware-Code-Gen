#include <bits/stdc++.h>
using namespace std;

int N, M;
vector<vector<int>> adj;
vector<bool> visited;
int ans = 0;

void dfs(int node, int depth) {
    if (depth == N) {
        ans++;
        return;
    }
    visited[node] = true;
    for (int next : adj[node]) {
        if (!visited[next]) {
            dfs(next, depth + 1);
        }
    }
    visited[node] = false;
}

int main() {
    cin >> N >> M;
    adj.resize(N + 1);
    visited.resize(N + 1, false);
    
    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    
    dfs(1, 1);
    cout << ans << endl;
    return 0;
}
