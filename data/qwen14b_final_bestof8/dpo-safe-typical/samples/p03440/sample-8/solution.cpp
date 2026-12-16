#include <bits/stdc++.h>

using namespace std;

class dsu {
public:
    vector<int> p;
    dsu(int n) : p(n) {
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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    
    dsu d(n);
    for (int i = 0; i < m; ++i) {
        int x, y;
        cin >> x >> y;
        d.unite(x, y);
    }
    
    vector<vector<int>> comp(n);
    for (int i = 0; i < n; ++i)
        comp[d.get(i)].push_back(a[i]);
    
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        if (!comp[i].empty())
            ++cnt;
    }
    
    if (cnt == 1) {
        cout << "0\n";
        return 0;
    }
    
    int choose = 2 * cnt - 2;
    long long ans = 0;
    vector<int> other;
    for (int i = 0; i < n; ++i) {
        if (!comp[i].empty()) {
            sort(begin(comp[i]), end(comp[i]));
            ans += comp[i][0];
            --choose;
            for (int j = 1; j < comp[i].size(); ++j)
                other.push_back(comp[i][j]);
        }
    }
    
    if (choose > other.size()) {
        cout << "Impossible\n";
        return 0;
    }
    
    sort(begin(other), end(other));
    for (int i = 0; i < choose; ++i)
        ans += other[i];
    
    cout << ans << '\n';
    return 0;
}
