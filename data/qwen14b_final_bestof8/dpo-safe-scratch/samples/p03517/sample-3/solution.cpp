#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 1e5 + 10;

struct edge {
    int u, v, w;
    bool operator<(const edge &other) const {
        return w < other.w;
    }
};

int n, m, k;
vector<int> c(MAXN);
vector<edge> e;
int fa[MAXN];
ll ans = 0;
int cnt = 0;

int find(int x) {
    if (fa[x] != x) fa[x] = find(fa[x]);
    return fa[x];
}

void merge(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx != fy) {
        fa[fx] = fy;
        cnt++;
    }
}

int main() {
    cin >> n >> m >> k;
    for (int i = 1; i <= n; i++) {
        cin >> c[i];
        if (c[i] == 0) c[i] = ++k;
    }
    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        e.push_back({u, v, w});
    }
    sort(e.begin(), e.end());
    for (int i = 1; i <= k; i++) fa[i] = i;
    for (auto &ed : e) {
        int u = ed.u, v = ed.v, w = ed.w;
        merge(c[u], c[v]);
        ans += w;
    }
    if (cnt != k - 1) cout << -1;
    else cout << ans;
    return 0;
}
