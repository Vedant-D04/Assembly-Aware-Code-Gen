#include <cstdio>
#include <vector>
#include <algorithm>
#include <numeric>

struct dsu {
    std::vector<int> p, sz;
    int n;

    dsu(int _n) : n(_n), p(_n), sz(_n, 1) {
        std::iota(p.begin(), p.end(), 0);
    }

    int get(int x) {
        while (x != p[x]) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }

    bool unite(int x, int y) {
        x = get(x);
        y = get(y);
        if (x == y) return false;
        if (sz[x] < sz[y]) std::swap(x, y);
        sz[x] += sz[y];
        p[y] = x;
        return true;
    }
};

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    std::vector<int> a(n);
    for (auto &x : a) scanf("%d", &x);

    dsu d(n);
    for (int i = 0; i < m; ++i) {
        int x, y;
        scanf("%d%d", &x, &y);
        d.unite(x, y);
    }

    std::vector<std::vector<int>> comp(n);
    for (int i = 0; i < n; ++i) {
        comp[d.get(i)].push_back(a[i]);
    }

    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        if (!comp[i].empty()) ++cnt;
    }

    if (cnt == 1) {
        printf("0\n");
        return 0;
    }

    int choose = 2 * cnt - 2;
    long long ans = 0;
    std::vector<int> other;

    for (int i = 0; i < n; ++i) {
        if (!comp[i].empty()) {
            std::sort(comp[i].begin(), comp[i].end());
            ans += comp[i][0];
            choose -= 1;
            other.insert(other.end(), comp[i].begin() + 1, comp[i].end());
        }
    }

    if (choose > (int)other.size()) {
        printf("Impossible\n");
        return 0;
    }

    std::nth_element(other.begin(), other.begin() + choose, other.end());

    for (int i = 0; i < choose; ++i) {
        ans += other[i];
    }

    printf("%lld\n", ans);
    return 0;
}
