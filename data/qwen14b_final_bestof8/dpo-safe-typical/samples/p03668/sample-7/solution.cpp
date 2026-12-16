#include <bits/stdc++.h>

using namespace std;

const int MAXN = 100001;
int n, gnd[MAXN];
int g[MAXN][MAXN];
bool vis[MAXN];

int dfs(int v) {
    vis[v] = true;
    int res = 1;
    for (int i = 0; i < n; ++i) {
        if (g[v][i] && !vis[i]) {
            res ^= dfs(i);
        }
    }
    gnd[v] = res;
    return res;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    cin >> n;

    for (int i = 0, u, v; i < n - 1; ++i) {
        cin >> u >> v;
        --u; --v;
        g[u][v] = g[v][u] = 1;
    }

    dfs(0);

    cout << (gnd[0] ? "Alice" : "Bob") << '\n';
}
