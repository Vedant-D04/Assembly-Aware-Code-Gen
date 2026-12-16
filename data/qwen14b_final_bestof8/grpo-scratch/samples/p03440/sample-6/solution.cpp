#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> values(N);
    for (int i = 0; i < N; ++i) {
        cin >> values[i];
    }

    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    // Check if the graph is already connected
    vector<bool> visited(N, false);
    auto dfs = [&](auto&& dfs, int u) -> void {
        visited[u] = true;
        for (int v : adj[u]) {
            if (!visited[v]) {
                dfs(dfs, v);
            }
        }
    };

    dfs(dfs, 0);
    bool isConnected = all_of(visited.begin(), visited.end(), [](bool v) { return v; });

    if (isConnected) {
        cout << 0 << endl;
        return 0;
    }

    // If not connected, we need to add edges
    // We need to connect all components
    vector<int> componentValues;
    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            int minValue = INT_MAX;
            dfs(dfs, i);
            for (int j = 0; j < N; ++j) {
                if (visited[j]) {
                    minValue = min(minValue, values[j]);
                }
            }
            componentValues.push_back(minValue);
        }
    }

    if (componentValues.size() <= 1) {
        cout << "Impossible" << endl;
        return 0;
    }

    sort(componentValues.begin(), componentValues.end());
    long long cost = 0;
    for (int i = 0; i < componentValues.size() - 1; ++i) {
        cost += componentValues[i] + componentValues[i + 1];
    }

    cout << cost << endl;
    return 0;
}
