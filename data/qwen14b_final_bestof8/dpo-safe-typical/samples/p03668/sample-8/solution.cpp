#include <bits/stdc++.h>

#define F first
#define S second
#define _sz(x) (int)x.size()

using namespace std;
using ll = long long;
using ld = long double;
using pii = pair<int, int>;

const int N = 1e5 + 20;
int n, gnd[N];
int g[N][N];

void dfs(int v) {
    for (int i = 0; i < n; ++i) {
        if (g[v][i] == 1) continue;
        dfs(i);
        gnd[v] ^= (gnd[i] + 1);
    }
}

int main() {
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    cin >> n;

    for (int i = 0, u, v; i < n - 1; ++i) {
        cin >> u >> v;
        --u, --v;
        g[u][v] = g[v][u] = 1;
    }

    dfs(0);

    cout << (gnd[0] ? "Alice" : "Bob") << '\n';
}
