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

    vector<bool> visited(N + 1, false);
    vector<int> current = {1};
    visited[1] = true;
    int iterations = 0;

    unordered_set<string> seen_states;
    string current_state = "";
    for (int v : current) {
        current_state += to_string(v) + " ";
    }
    seen_states.insert(current_state);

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

        current = found;
        iterations++;

        if (current.empty()) {
            cout << iterations - 1 << "\n";
            return 0;
        }

        string next_state = "";
        for (int v : current) {
            next_state += to_string(v) + " ";
        }

        if (seen_states.find(next_state) != seen_states.end()) {
            cout << "-1\n";
            return 0;
        }

        seen_states.insert(next_state);
    }

    return 0;
}
