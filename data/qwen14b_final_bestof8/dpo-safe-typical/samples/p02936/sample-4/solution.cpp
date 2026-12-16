#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<vector<int>> adj(n);
    for(int i = 0; i < n-1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[--a].push_back(--b);
        adj[b].push_back(a);
    }

    vector<int> increment(n, 0);
    for(int i = 0; i < q; ++i) {
        int p, x;
        cin >> p >> x;
        increment[--p] += x;
    }

    vector<int> cnt(n, 0);
    function<void(int, int)> dfs = [&](int v, int parent) {
        cnt[v] += increment[v];
        for(int nv : adj[v]) {
            if(nv == parent) continue;
            dfs(nv, v);
            cnt[v] += cnt[nv];
        }
    };

    dfs(0, -1);

    for(int i = 0; i < n; ++i) {
        if(i > 0) cout << ' ';
        cout << cnt[i];
    }
    cout << '\n';

    return 0;
}
