#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> depth, parent, dist;

void dfs(int node, int par, int d) {
    depth[node] = d;
    parent[node] = par;
    for (int child : adj[node]) {
        if (child != par) {
            dfs(child, node, d + 1);
        }
    }
}

int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    while (depth[u] > depth[v]) {
        u = parent[u];
    }
    if (u == v) return u;
    while (parent[u] != parent[v]) {
        u = parent[u];
        v = parent[v];
    }
    return parent[u];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    adj.resize(N + 1);
    depth.resize(N + 1);
    parent.resize(N + 1);
    dist.resize(N + 1);
    
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    
    dfs(1, 0, 0);
    
    vector<int> result(N + 1);
    for (int i = 2; i <= N; ++i) {
        int u = i;
        int v = 1;
        int d = 0;
        while (u != v) {
            if (depth[u] < depth[v]) swap(u, v);
            int l = lca(u, v);
            if (l == u) {
                d++;
                u = parent[u];
            } else if (l == v) {
                d++;
                v = parent[v];
            } else {
                d += 2;
                u = parent[u];
                v = parent[v];
            }
        }
        result[i] = d;
    }
    
    for (int i = 2; i <= N; ++i) {
        cout << result[i] << " ";
    }
    cout << "\n";
    
    return 0;
}
