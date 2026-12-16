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
    vector<vector<int>> comp(n);
    for (int i = 0; i < n; i++) {
        comp[d.get(i)].push_back(a[i]);
    }
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (!comp[i].empty()) {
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
    for (int i = 0; i < n; i++) {
        if (!comp[i].empty()) {
            nth_element(comp[i].begin(), comp[i].begin()+1, comp[i].end());
            ans += comp[i][0];
            choose--;
            for (int j = 1; j < comp[i].size(); j++) {
                other.push_back(comp[i][j]);
            }
        }
    }
    if (choose > (int) other.size()) {
        puts("Impossible");
        return 0;
    }
    nth_element(other.begin(), other.begin()+choose, other.end());
    for (int i = 0; i < choose; i++) {
        ans += other[i];
    }
    cout << ans << '\n';
    return 0;
}
