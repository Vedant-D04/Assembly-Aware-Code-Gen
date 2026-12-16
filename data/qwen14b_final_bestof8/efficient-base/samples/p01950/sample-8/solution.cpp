#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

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
    vector<bool> in_current(N + 1, false);
    vector<bool> next_current(N + 1, false);

    queue<int> q;
    q.push(1);
    in_current[1] = true;

    int iterations = 0;
    while (!q.empty()) {
        int size = q.size();
        bool all_visited = true;

        for (int i = 0; i < size; ++i) {
            int v = q.front();
            q.pop();
            in_current[v] = false;
            visited[v] = true;

            for (int u : adj[v]) {
                if (!visited[u]) {
                    next_current[u] = true;
                    q.push(u);
                    all_visited = false;
                }
            }
        }

        if (all_visited) {
            cout << iterations << '\n';
            return 0;
        }

        swap(in_current, next_current);
        next_current.assign(N + 1, false);
        ++iterations;
    }

    cout << -1 << '\n';
    return 0;
}
