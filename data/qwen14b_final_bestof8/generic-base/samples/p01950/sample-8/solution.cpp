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
    bool infinite_loop = false;

    while (true) {
        vector<int> found;
        for (int v : current) {
            for (int u : adj[v]) {
                if (!visited[u]) {
                    found.push_back(u);
                    visited[u] = true;
                }
            }
        }
        if (found.empty()) break;
        if (found.size() == n - 1 && !visited[1]) {
            infinite_loop = true;
            break;
        }
        current = move(found);
        ++iterations;
    }

    if (infinite_loop) {
        cout << -1 << '\n';
    } else {
        cout << iterations << '\n';
    }

    return 0;
}
