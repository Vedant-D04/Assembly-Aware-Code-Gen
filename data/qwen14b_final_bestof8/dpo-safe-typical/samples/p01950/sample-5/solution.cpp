#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<bool> visited(n, false);
    unordered_set<int> current;
    current.insert(0);
    int iterations = 0;

    bool will_stop = false;
    while (!will_stop) {
        unordered_set<int> next;
        will_stop = true;
        for (int v : current) {
            visited[v] = true;
            for (int u : adj[v]) {
                if (!visited[u]) {
                    next.insert(u);
                    will_stop = false;
                }
            }
        }
        if (next.empty()) break;
        current = move(next);
        ++iterations;
    }

    if (will_stop && iterations <= n) {
        cout << iterations - 1 << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}
