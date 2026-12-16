#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int maxn = 2e5 + 5;
vector<int> adj[maxn];
int n, q, a, b, p, x;
ll lazy[maxn], ans[maxn];

void dfs(int v, int par) {
    for (auto &ch : adj[v]) {
        if (ch == par) continue;
        lazy[ch] += lazy[v];
        dfs(ch, v);
    }
    ans[v] += lazy[v];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> q;
    for (int i = 0; i < n - 1; i++) {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    for (int i = 0; i < q; i++) {
        cin >> p >> x;
        lazy[p] += x;
    }

    dfs(1, -1);

    for (int i = 1; i <= n; i++) {
        cout << ans[i] << (i < n ? ' ' : '\n');
    }

    return 0;
}
