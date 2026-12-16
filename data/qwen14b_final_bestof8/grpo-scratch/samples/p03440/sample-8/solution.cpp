#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> a(N);
    for (int &value : a) {
        cin >> value;
    }

    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<bool> visited(N, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

    auto dfs = [&](auto &&dfs, int node) -> void {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfs(dfs, neighbor);
            }
        }
    };

    int components = 0;
    long long total_cost = 0;

    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            dfs(dfs, i);
            components++;
        }
    }

    if (components == 1) {
        cout << 0 << endl;
        return 0;
    }

    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            pq.push({a[i], i});
        }
    }

    if (pq.size() < components - 1) {
        cout << "Impossible" << endl;
        return 0;
    }

    while (components > 1) {
        int u = pq.top().second;
        pq.pop();
        visited[u] = true;
        total_cost += a[u];
        components--;
    }

    cout << total_cost << endl;

    return 0;
}
