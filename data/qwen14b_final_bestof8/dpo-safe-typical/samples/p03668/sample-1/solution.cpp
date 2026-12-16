#include <bits/stdc++.h>

using namespace std;

const int MAXN = 100005;
int n, gnd[MAXN];
vector<int> g[MAXN];

void dfs(int v, int par = -1) {
    for (int u : g[v]) {
        if (u == par) continue;
        dfs(u, v);
        gnd[v] ^= (gnd[u] + 1);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    cin >> n;

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u, --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    dfs(0);

    cout << (gnd[0] ? "Alice" : "Bob") << '\n';
}
