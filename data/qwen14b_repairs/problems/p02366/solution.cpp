#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> disc, low;
vector<bool> visited, ap;
int dfs_time = 0;

void dfs(int u, int parent) {
    visited[u] = true;
    disc[u] = low[u] = ++dfs_time;

    int children = 0;
    for (int v : adj[u]) {
        if (!visited[v]) {
            children++;
            dfs(v, u);

            low[u] = min(low[u], low[v]);

            if (parent == -1 && children > 1)
                ap[u] = true;

            if (parent != -1 && low[v] >= disc[u])
                ap[u] = true;
        } else if (v != parent) {
            low[u] = min(low[u], disc[v]);
        }
    }
}

vector<int> findArticulationPoints(int V, int E) {
    adj.resize(V);
    disc.resize(V, -1);
    low.resize(V, -1);
    visited.resize(V, false);
    ap.resize(V, false);

    for (int i = 0; i < E; ++i) {
        int s, t;
        cin >> s >> t;
        adj[s].push_back(t);
        adj[t].push_back(s);
    }

    for (int i = 0; i < V; ++i) {
        if (!visited[i])
            dfs(i, -1);
    }

    vector<int> result;
    for (int i = 0; i < V; ++i) {
        if (ap[i])
            result.push_back(i);
    }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int V, E;
    cin >> V >> E;

    vector<int> articulationPoints = findArticulationPoints(V, E);

    for (int point : articulationPoints) {
        cout << point << "\n";
    }

    return 0;
}
