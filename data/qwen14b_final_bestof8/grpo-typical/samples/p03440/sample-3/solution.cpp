#include <bits/stdc++.h>

using namespace std;

class dsu {
public:
    vector<int> p;
    int n;

    dsu(int _n) : n(_n), p(_n) {
        iota(p.begin(), p.end(), 0);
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
    for (const auto& c : comp) {
        if (!c.empty()) {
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
        if (!c.empty()) {
            sort(c.begin(), c.end());
            ans += c[0];
            choose--;
            for (size_t j = 1; j < c.size(); j++) {
                other.push_back(c[j]);
            }
        }
    }
    if (choose > (int)other.size()) {
        puts("Impossible");
        return 0;
    }
    make_heap(other.begin(), other.end(), greater<int>());
    while (choose--) {
        pop_heap(other.begin(), other.end(), greater<int>());
        ans += other.back();
        other.pop_back();
    }
    cout << ans << '\n';
    return 0;
}
