#include <iostream>
#include <vector>
#include <unordered_set>
#include <queue>

using namespace std;

int main() {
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
            current = found;
            visited.insert(current.begin(), current.end());
            iterations++;

            if (visited.size() == N) {
                will_stop = true;
            }
        }
    }

    if (visited.size() == N) {
        cout << iterations << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}
