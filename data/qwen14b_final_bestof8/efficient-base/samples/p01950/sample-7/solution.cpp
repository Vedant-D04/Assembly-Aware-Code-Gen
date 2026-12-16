#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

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

    unordered_set<int> current = {1};
    unordered_set<int> visited = {1};
    int iterations = 0;

    while (visited.size() < N) {
        unordered_set<int> found;
        for (int v : current) {
            for (int u : adj[v]) {
                if (visited.find(u) == visited.end()) {
                    found.insert(u);
                }
            }
        }

        if (found.empty()) {
            cout << -1 << '\n';
            return 0;
        }

        current.swap(found);
        visited.insert(current.begin(), current.end());
        ++iterations;
    }

    cout << iterations << '\n';
    return 0;
}
