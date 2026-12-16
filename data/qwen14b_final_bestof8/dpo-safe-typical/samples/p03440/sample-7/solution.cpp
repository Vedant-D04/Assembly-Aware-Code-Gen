#include <cstdio>
#include <vector>
#include <algorithm>

class dsu {
public:
    std::vector<int> p;
    int n;

    dsu(int _n) : n(_n), p(_n) {
        for (int i = 0; i < n; ++i) {
            p[i] = i;
        }
    }

    int get(int x) {
        return (x == p[x] ? x : (p[x] = get(p[x])));
    }

    bool unite(int x, int y) {
        x = get(x);
        y = get(y);
        if (x != y) {
            p[x] = y;
            return true;
        }
        return false;
    }
};

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a[i]);
    }
    dsu d(n);
    for (int i = 0; i < m; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        d.unite(x, y);
    }
    std::vector<std::vector<int>> comp(n);
    for (int i = 0; i < n; ++i) {
        comp[d.get(i)].push_back(a[i]);
    }
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        if (!comp[i].empty()) {
            ++cnt;
        }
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
            --choose;
            for (size_t j = 1; j < comp[i].size(); ++j) {
                other.push_back(comp[i][j]);
            }
        }
    }
    if (choose > (int)other.size()) {
        printf("Impossible\n");
        return 0;
    }
    std::sort(other.begin(), other.end());
    for (int i = 0; i < choose; ++i) {
        ans += other[i];
    }
    printf("%lld\n", ans);
    return 0;
}
