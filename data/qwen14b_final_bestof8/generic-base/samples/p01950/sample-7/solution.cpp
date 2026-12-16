#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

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

    unordered_set<int> visited;
    unordered_set<int> current = {1};
    visited.insert(1);

    int iterations = 0;
    bool will_stop = false;

    while (!will_stop) {
        unordered_set<int> found;
        for (int v : current) {
            for (int u : adj[v]) {
                if (visited.find(u) == visited.end()) {
                    found.insert(u);
                }
            }
        }

        if (found.empty()) {
            will_stop = true;
        } else {
            current = move(found);
            for (int v : current) {
                visited.insert(v);
            }
            iterations++;
        }

        if (visited.size() == n) {
            break;
        }
    }

    if (visited.size() != n) {
        cout << "-1\n";
    } else {
        cout << iterations << "\n";
    }

    return 0;
}
