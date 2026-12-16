#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> current = {1};
    vector<bool> visited(N + 1);
    visited[1] = true;

    int iterations = 0;
    unordered_set<int> all_vertices;
    for (int i = 1; i <= N; ++i) {
        all_vertices.insert(i);
    }

    while (true) {
        vector<int> found;
        for (int v : current) {
            for (int u : adj[v]) {
                if (!visited[u]) {
                    visited[u] = true;
                    found.push_back(u);
                }
            }
        }

        if (found.empty()) {
            break;
        }

        if (found.size() == N) {
            cout << iterations + 1 << "\n";
            return 0;
        }

        current = move(found);
        iterations++;

        if (current.size() == N) {
            cout << iterations << "\n";
            return 0;
        }

        if (all_of(current.begin(), current.end(), [&](int v) { return visited[v]; })) {
            cout << -1 << "\n";
            return 0;
        }
    }

    cout << -1 << "\n";
    return 0;
}
