#include <iostream>
#include <vector>
#include <unordered_set>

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
    unordered_set<int> visited = current;
    unordered_set<int> found;

    int iterations = 0;
    bool will_stop = false;

    while (!will_stop) {
        found.clear();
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
        }

        if (visited.size() == N) {
            break;
        }
    }

    if (visited.size() != N) {
        cout << "-1\n";
    } else {
        cout << iterations << "\n";
    }

    return 0;
}
