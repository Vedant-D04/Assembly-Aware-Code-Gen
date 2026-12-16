#include <bits/stdc++.h>
using namespace std;

struct dsu {
    vector<int> p, sz;
    int components;

    dsu(int n) : p(n), sz(n, 1), components(n) {
        iota(p.begin(), p.end(), 0);
    }

    int get(int x) {
        return p[x] == x ? x : (p[x] = get(p[x]));
    }

    bool unite(int x, int y) {
        x = get(x);
        y = get(y);
        if (x == y) return false;
        if (sz[x] < sz[y]) swap(x, y);
        p[y] = x;
        sz[x] += sz[y];
        --components;
        return true;
    }
};

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a[i]);
    }
    dsu d(n);
    for (int i = 0; i < m; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        d.unite(x, y);
    }
    if (d.components == 1) {
        printf("0\n");
        return 0;
    }
    vector<pair<int, int>> comp;
    for (int i = 0; i < n; ++i) {
        int root = d.get(i);
        if (comp.empty() || comp.back().first != root) {
            comp.emplace_back(root, a[i]);
        } else {
            comp.back().second = min(comp.back().second, a[i]);
        }
    }
    sort(comp.begin(), comp.end(), [](const auto& l, const auto& r) {
        return l.second < r.second;
    });
    long long ans = 0;
    for (int i = 0; i < d.components - 1; ++i) {
        ans += comp[i].second;
    }
    printf("%lld\n", ans);
    return 0;
}
