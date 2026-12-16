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
    vector<unordered_set<int>> states;
    unordered_set<int> current = {1};
    visited.insert(1);

    int iterations = 0;
    bool foundCycle = false;

    while (true) {
        unordered_set<int> found;
        for (int v : current) {
            for (int u : adj[v]) {
                if (visited.find(u) == visited.end()) {
                    found.insert(u);
                }
            }
        }

        if (found.empty()) {
            break;
        }

        states.push_back(current);
        current = found;

        if (states.size() > N) {
            for (size_t i = 0; i < states.size() - N; ++i) {
                if (states[i] == current) {
                    foundCycle = true;
                    break;
                }
            }
        }

        if (foundCycle) {
            cout << -1 << endl;
            return 0;
        }

        for (int u : current) {
            visited.insert(u);
        }

        ++iterations;
    }

    cout << iterations << endl;
    return 0;
}
