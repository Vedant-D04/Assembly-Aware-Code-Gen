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
    queue<unordered_set<int>> q;
    unordered_set<int> start = {1};
    q.push(start);
    visited.insert(1);

    int iterations = 0;
    while (!q.empty()) {
        unordered_set<int> current = q.front();
        q.pop();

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

        if (found.size() == N - 1) {
            ++iterations;
            break;
        }

        q.push(found);
        for (int u : found) {
            visited.insert(u);
        }

        ++iterations;
    }

    if (visited.size() == N) {
        cout << iterations << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}
