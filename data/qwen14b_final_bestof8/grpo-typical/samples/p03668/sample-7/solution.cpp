#include <bits/stdc++.h>
using namespace std;

constexpr int N = 1e5 + 20;
int n, gnd[N];
vector<int> g[N];

void dfs(int v, int par) {
    for (int u : g[v]) {
        if (u == par) continue;
        dfs(u, v);
        gnd[v] ^= (gnd[u] + 1);
    }
}

int main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    cin >> n;
    for (int i = 0, u, v; i < n - 1; ++i) {
        cin >> u >> v;
        g[u-1].push_back(v-1);
        g[v-1].push_back(u-1);
    }

    dfs(0, -1);
    cout << (gnd[0] ? "Alice" : "Bob") << '\n';
}
