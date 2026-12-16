#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 1e5 + 10;
int n, gnd[N];
vector<int> g[N];

void dfs(int v, int par = -1) {
    for (int i = 0; i < g[v].size(); ++i) {
        int u = g[v][i];
        if (u == par) continue;
        dfs(u, v);
        gnd[v] ^= (gnd[u] + 1);
    }
}

int main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    cin >> n;

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    dfs(0);

    cout << (gnd[0] ? "Alice" : "Bob") << '\n';
}
