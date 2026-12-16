#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<pair<int, int>> updates;
vector<int> counters;
vector<int> in, out;
int timer = 0;

void dfs(int v, int p) {
    in[v] = ++timer;
    for (int u : adj[v]) {
        if (u != p) {
            dfs(u, v);
        }
    }
    out[v] = timer;
}

bool is_ancestor(int u, int v) {
    return in[u] <= in[v] && out[u] >= out[v];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    adj.resize(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    updates.resize(Q);
    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        updates[i] = {p, x};
    }

    counters.assign(N + 1, 0);
    in.resize(N + 1, 0);
    out.resize(N + 1, 0);

    dfs(1, -1);

    // Process updates
    for (int i = 0; i < Q; ++i) {
        int p, x;
        tie(p, x) = updates[i];
        counters[p] += x;
    }

    // Propagate updates
    vector<int> stack;
    for (int i = 1; i <= N; ++i) {
        if (!stack.empty() && is_ancestor(i, stack.back())) {
            counters[i] += counters[stack.back()];
            stack.pop_back();
        }
        stack.push_back(i);
    }

    // Output the results
    for (int i = 1; i <= N; ++i) {
        if (i > 1) cout << " ";
        cout << counters[i];
    }
    cout << "\n";

    return 0;
}
