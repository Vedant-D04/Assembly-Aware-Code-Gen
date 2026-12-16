#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> counters;
vector<pair<int, int>> updates;
vector<int> enter_time, exit_time;
int timer = 0;

void dfs(int node, int parent) {
    enter_time[node] = ++timer;
    for (int neighbor : adj[node]) {
        if (neighbor != parent) {
            dfs(neighbor, node);
        }
    }
    exit_time[node] = timer;
}

bool is_ancestor(int u, int v) {
    return enter_time[u] <= enter_time[v] && exit_time[u] >= exit_time[v];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    adj.resize(N + 1);
    counters.assign(N + 1, 0);
    enter_time.assign(N + 1, 0);
    exit_time.assign(N + 1, 0);

    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, -1);

    updates.resize(Q);
    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        updates[i] = {p, x};
    }

    for (const auto& [p, x] : updates) {
        for (int i = 1; i <= N; ++i) {
            if (is_ancestor(p, i)) {
                counters[i] += x;
            }
        }
    }

    for (int i = 1; i <= N; ++i) {
        cout << counters[i] << (i == N ? "\n" : " ");
    }

    return 0;
}
