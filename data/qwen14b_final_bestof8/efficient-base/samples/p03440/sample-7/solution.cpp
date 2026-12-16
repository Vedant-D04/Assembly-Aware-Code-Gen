#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> a(N);
    for (int &val : a) cin >> val;

    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<bool> visited(N, false);
    function<void(int)> dfs = [&](int v) {
        visited[v] = true;
        for (int u : adj[v]) {
            if (!visited[u]) dfs(u);
        }
    };

    long long min_cost = 0;
    int components = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            ++components;
            dfs(i);
            pq.push({a[i], i});
        }
    }

    if (components == 1) {
        cout << "0\n";
        return 0;
    } else if (components > M + 1) {
        cout << "Impossible\n";
        return 0;
    }

    while (components > 1) {
        auto [cost, vertex] = pq.top();
        pq.pop();
        if (pq.empty()) {
            cout << "Impossible\n";
            return 0;
        }
        auto [next_cost, next_vertex] = pq.top();
        pq.pop();
        min_cost += cost + next_cost;
        --components;
        pq.push({cost + next_cost, -1});
    }

    cout << min_cost << "\n";
    return 0;
}
