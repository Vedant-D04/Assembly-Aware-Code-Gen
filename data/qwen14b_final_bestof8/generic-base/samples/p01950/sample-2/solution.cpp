#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<unordered_set<int>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].insert(v);
        adj[v].insert(u);
    }

    vector<bool> visited(N + 1, false);
    vector<int> current = {1};
    visited[1] = true;
    int iterations = 0;
    unordered_set<int> seen_states;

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
        if (found.empty()) break;

        sort(found.begin(), found.end());
        auto state = vector<int>(found.begin(), found.end());
        auto it = seen_states.find(state[0]);
        if (it != seen_states.end() && equal(it->begin(), it->end(), state.begin())) {
            cout << -1 << '\n';
            return 0;
        }
        seen_states.insert(state);

        current = move(found);
        ++iterations;
    }

    cout << iterations << '\n';
    return 0;
}
