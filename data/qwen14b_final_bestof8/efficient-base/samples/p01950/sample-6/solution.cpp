#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<bool> visited(n + 1);
    vector<int> current = {1};
    visited[1] = true;
    int iterations = 0;

    while (true) {
        vector<int> found;
        bool all_visited = true;
        for (int v : current) {
            for (int u : adj[v]) {
                if (!visited[u]) {
                    visited[u] = true;
                    all_visited = false;
                    found.push_back(u);
                }
            }
        }
        if (all_visited) {
            break;
        }
        current = found;
        ++iterations;
        if (iterations > n) {
            cout << -1 << '\n';
            return 0;
        }
    }

    cout << iterations << '\n';
    return 0;
}
