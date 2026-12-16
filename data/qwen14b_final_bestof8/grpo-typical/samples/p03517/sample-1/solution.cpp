#include <bits/stdc++.h>
#define int long long
#define bp __builtin_popcountll
#define pb push_back
#define in(s) freopen(s, "r", stdin);
#define out(s) freopen(s, "w", stdout);
#define inout(s, end1, end2) freopen((string(s) + "." + end1).c_str(), "r", stdin), \
    freopen((string(s) + "." + end2).c_str(), "w", stdout);
#define fi first
#define se second
#define bw(i, r, l) for (int i = r - 1; i >= l; i--)
#define fw(i, l, r) for (int i = l; i < r; i++)
#define fa(i, x) for (auto i: x)
using namespace std;
const int mod = 1e9 + 7, inf = 1061109567;
const long long infll = 4557430888798830399;
const int N = 2e5 + 5;
struct Edge {
    int from, to, cost;
    bool operator<(const Edge &rhs) const {
        return cost < rhs.cost;
    }
} e[N];
int n, m, k, c[N], newID[N], maxCost[N];

struct DSU {
    int n, p[N], sz[N];
    void init(int _n) {
        n = _n;
        for (int i = 0; i < n; i++) {
            p[i] = i;
            sz[i] = 1;
        }
    }
    int getp(int u) {
        if (u == p[u]) return u;
        return p[u] = getp(p[u]);
    }
    bool joint(int u, int v) {
        u = getp(u);
        v = getp(v);
        if (u == v) return false;
        if (sz[u] < sz[v]) swap(u, v);
        sz[u] += sz[v];
        p[v] = u;
        return true;
    }
} groups, spanningTree;

inline int getp(DSU &dsu, int u) {
    return dsu.p[u] == u ? u : (dsu.p[u] = getp(dsu, dsu.p[u]));
}

inline bool joint(DSU &dsu, int u, int v) {
    u = getp(dsu, u);
    v = getp(dsu, v);
    if (u == v) return false;
    if (dsu.sz[u] < dsu.sz[v]) swap(u, v);
    dsu.sz[u] += dsu.sz[v];
    dsu.p[v] = u;
    return true;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    cin >> n >> m >> k;
    for (int i = 0; i < n; i++) {
        cin >> c[i];
        c[i]--;
    }
    int ptr = k;
    memset(newID, -1, sizeof newID);
    for (int i = 0; i < n; i++) {
        if (c[i] == -1) newID[i] = ptr++;
        else newID[i] = c[i];
    }
    for (int i = 0; i < m; i++) {
        cin >> e[i].from >> e[i].to >> e[i].cost;
        e[i].from--;
        e[i].to--;
    }
    sort(e, e + m);
    groups.init(ptr);
    for (int i = 0; i < m; i++) {
        joint(groups, newID[e[i].from], newID[e[i].to]);
    }
    int cntGroups = 0;
    for (int i = 0; i < ptr; i++) {
        if (getp(groups, i) == i) cntGroups++;
    }
    int cntUnknown = ptr - k;
    if (cntUnknown < cntGroups - 1) {
        cout << "-1";
        return 0;
    }
    int ans = 0;
    spanningTree.init(ptr);
    int cntEdges = 0;
    for (int i = 0; i < m; i++) {
        if (cntEdges == k - 1) break;
        if (joint(spanningTree, newID[e[i].from], newID[e[i].to])) {
            ans += e[i].cost;
            cntEdges++;
        }
    }
    cout << ans;
    return 0;
}
