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

    unordered_set<int> visited;
    unordered_set<int> current = {1};
    visited.insert(1);

    int iterations = 0;
    bool finite_loop = false;

    while (!finite_loop && current.size() != N) {
        unordered_set<int> found;
        for (int v : current) {
            for (int u : adj[v]) {
                if (visited.find(u) == visited.end()) {
                    found.insert(u);
                }
            }
        }

        if (found.empty()) {
            finite_loop = true;
            break;
        }

        current = found;
        visited.insert(found.begin(), found.end());
        iterations++;
    }

    if (finite_loop) {
        cout << -1 << "\n";
    } else {
        cout << iterations << "\n";
    }

    return 0;
}
