#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<int> size(n + 1, 1);
    function<void(int, int)> dfs = [&](int u, int p) {
        for (int v : adj[u]) {
            if (v != p) {
                dfs(v, u);
                size[u] += size[v];
            }
        }
    };

    dfs(1, 0);

    int total_size = size[1];
    if (total_size % 2 == 1) {
        cout << "Alice\n";
    } else {
        cout << "Bob\n";
    }

    return 0;
}
