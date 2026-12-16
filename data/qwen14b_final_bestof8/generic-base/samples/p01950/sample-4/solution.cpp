#include <iostream>
#include <vector>
#include <unordered_set>
#include <queue>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int U, V;
        cin >> U >> V;
        adj[U].push_back(V);
        adj[V].push_back(U);
    }

    unordered_set<int> visited;
    unordered_set<int> current = {1};
    visited.insert(1);

    int iterations = 0;
    bool will_stop = false;

    while (!will_stop) {
        unordered_set<int> next;
        for (int v : current) {
            for (int u : adj[v]) {
                if (visited.find(u) == visited.end()) {
                    next.insert(u);
                }
            }
        }

        if (next.empty()) {
            will_stop = true;
        } else {
            current = next;
            for (int v : current) {
                visited.insert(v);
            }
            ++iterations;
        }

        if (visited.size() == N) {
            cout << iterations << "\n";
            return 0;
        }

        // Detect cycle
        if (iterations > 2 * N) {
            cout << "-1\n";
            return 0;
        }
    }

    return 0;
}
