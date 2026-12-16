#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<vector<int>> adj(n);
    int a, b;
    for(int i = 0; i < n-1; ++i) {
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<pair<int, int>> ops(q);
    for(int i = 0; i < q; ++i) {
        cin >> ops[i].first >> ops[i].second;
        ops[i].first--;
    }

    vector<int> cnt(n, 0);
    vector<int> depth(n, 0);
    vector<int> parent(n, -1);
    vector<int> start(n, 0);
    vector<int> end(n, 0);
    int time = 0;

    function<void(int, int)> dfs = [&](int u, int p) {
        parent[u] = p;
        depth[u] = p == -1 ? 0 : depth[p] + 1;
        start[u] = time++;
        for(int v : adj[u]) {
            if(v != p) {
                dfs(v, u);
            }
        }
        end[u] = time;
    };

    dfs(0, -1);

    vector<int> bit(n + 1, 0);

    auto update = [&](int idx, int val) {
        while(idx <= n) {
            bit[idx] += val;
            idx += idx & -idx;
        }
    };

    auto query = [&](int idx) {
        int sum = 0;
        while(idx > 0) {
            sum += bit[idx];
            idx -= idx & -idx;
        }
        return sum;
    };

    for(const auto& op : ops) {
        int u = op.first;
        int val = op.second;
        update(start[u] + 1, val);
        update(end[u] + 1, -val);
    }

    vector<int> result(n, 0);
    for(int i = 0; i < n; ++i) {
        result[i] = query(start[i] + 1);
    }

    for(int i = 0; i < n; ++i) {
        cout << result[i] << ' ';
    }
    cout << '\n';

    return 0;
}
