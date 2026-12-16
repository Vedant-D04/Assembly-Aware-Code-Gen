#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> a(N);
    for (int &v : a) cin >> v;

    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<bool> visited(N, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

    auto dfs = [&](auto &&self, int node) -> void {
        visited[node] = true;
        pq.push({-a[node], node});
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                self(self, neighbor);
            }
        }
    };

    long long min_cost = 0;
    int components = 0;

    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            ++components;
            dfs(dfs, i);
            while (pq.size() > 1) {
                pq.pop();
            }
            if (pq.empty()) {
                cout << "Impossible\n";
                return 0;
            }
            min_cost -= pq.top().first;
            pq.pop();
        }
    }

    if (components > 1) {
        cout << "Impossible\n";
    } else {
        cout << min_cost << '\n';
    }

    return 0;
}
