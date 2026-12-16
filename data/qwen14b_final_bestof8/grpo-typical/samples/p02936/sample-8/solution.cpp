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
        --a, --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> increment(n, 0);
    for(int i = 0; i < q; ++i) {
        cin >> a >> b;
        --a;
        increment[a] += b;
    }

    vector<int> result(n, 0);
    function<void(int, int)> dfs = [&](int u, int parent) {
        result[u] += increment[u];
        for(int v : adj[u]) {
            if(v == parent) continue;
            dfs(v, u);
            result[u] += result[v];
        }
    };

    dfs(0, -1);

    for(int i = 0; i < n; ++i) {
        cout << result[i] << (i < n-1 ? ' ' : '\n');
    }

    return 0;
}
