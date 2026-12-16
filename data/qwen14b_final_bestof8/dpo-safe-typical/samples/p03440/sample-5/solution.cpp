#include <bits/stdc++.h>

using namespace std;

class dsu {
public:
    vector<int> p, sz;
    int n;

    dsu(int _n) : n(_n), p(_n), sz(_n, 1) {
        iota(p.begin(), p.end(), 0);
    }

    inline int get(int x) {
        return (x == p[x] ? x : (p[x] = get(p[x])));
    }

    inline bool unite(int x, int y) {
        x = get(x);
        y = get(y);
        if (x != y) {
            if (sz[x] < sz[y]) {
                swap(x, y);
            }
            p[y] = x;
            sz[x] += sz[y];
            return true;
        }
        return false;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    dsu d(n);
    for (int i = 0; i < m; ++i) {
        int x, y;
        cin >> x >> y;
        d.unite(x, y);
    }
    vector<pair<long long, int>> comp[n];
    for (int i = 0; i < n; ++i) {
        comp[d.get(i)].emplace_back(a[i], i);
    }
    int cnt = 0;
    long long ans = 0;
    vector<pair<long long, int>> other;
    for (int i = 0; i < n; ++i) {
        if (!comp[i].empty()) {
            cnt++;
            sort(comp[i].begin(), comp[i].end());
            ans += comp[i][0].first;
            for (int j = 1; j < (int)comp[i].size(); ++j) {
                other.emplace_back(comp[i][j]);
            }
        }
    }
    if (cnt == 1) {
        cout << "0\n";
        return 0;
    }
    if (cnt - 1 > (int)other.size()) {
        cout << "Impossible\n";
        return 0;
    }
    sort(other.begin(), other.end());
    for (int i = 0; i < cnt - 1; ++i) {
        ans += other[i].first;
    }
    cout << ans << '\n';
    return 0;
}
