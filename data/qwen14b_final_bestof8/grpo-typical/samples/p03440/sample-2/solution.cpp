#include <bits/stdc++.h>

using namespace std;

class dsu {
public:
    vector<int> p;
    int n;

    dsu(int _n) : n(_n) {
        p.resize(n);
        iota(p.begin(), p.end(), 0);
    }

    inline int get(int x) {
        return (x == p[x] ? x : (p[x] = get(p[x])));
    }

    inline bool unite(int x, int y) {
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
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }
    dsu d(n);
    for (int i = 0; i < m; i++) {
        int x, y;
        scanf("%d %d", &x, &y);
        d.unite(x, y);
    }
    vector<pair<int, vector<int>>> comp(n);
    for (int i = 0; i < n; i++) {
        int root = d.get(i);
        comp[root].second.push_back(a[i]);
        if (comp[root].first == 0) {
            comp[root].first = root;
        }
    }
    int cnt = 0;
    for (const auto& c : comp) {
        if (!c.second.empty()) {
            cnt++;
        }
    }
    if (cnt == 1) {
        puts("0");
        return 0;
    }
    int choose = 2 * cnt - 2;
    long long ans = 0;
    vector<int> other;
    for (auto& c : comp) {
        if (!c.second.empty()) {
            sort(c.second.begin(), c.second.end());
            ans += c.second[0];
            choose--;
            for (size_t j = 1; j < c.second.size(); j++) {
                other.push_back(c.second[j]);
            }
        }
    }
    if (choose > (int)other.size()) {
        puts("Impossible");
        return 0;
    }
    sort(other.begin(), other.end());
    for (int i = 0; i < choose; i++) {
        ans += other[i];
    }
    cout << ans << '\n';
    return 0;
}
