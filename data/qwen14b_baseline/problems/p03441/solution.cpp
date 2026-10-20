#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> depth, parent;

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
    int diff = depth[u] - depth[v];
    while (diff--) {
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
    adj.resize(N);
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    depth.resize(N, 0);
    parent.resize(N, -1);
    dfs(0, -1, 0);

    int K = 0;
    vector<int> chosen;
    for (int i = 0; i < N; ++i) {
        bool unique = true;
        for (int j : chosen) {
            if (lca(i, j) == i || lca(i, j) == j) {
                unique = false;
                break;
            }
        }
        if (unique) {
            chosen.push_back(i);
            K++;
        }
    }

    cout << K << "\n";
    return 0;
}
