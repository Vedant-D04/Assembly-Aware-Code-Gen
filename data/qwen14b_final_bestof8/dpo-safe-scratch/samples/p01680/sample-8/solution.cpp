#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

vector<int> dsu;
int find(int x) {
    return dsu[x] < 0 ? x : dsu[x] = find(dsu[x]);
}

void unite(int x, int y) {
    x = find(x);
    y = find(y);
    if (x == y) return;
    if (dsu[x] > dsu[y]) swap(x, y);
    dsu[x] += dsu[y];
    dsu[y] = x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    while (true) {
        int n, m;
        cin >> n >> m;
        if (n == 0 && m == 0) break;
        dsu.assign(n + 1, -1);
        for (int i = 0; i < m; ++i) {
            int a, b;
            cin >> a >> b;
            unite(a, b);
        }
        set<int> roots;
        for (int i = 1; i <= n; ++i) {
            roots.insert(find(i));
        }
        long long ans = 1;
        for (auto &r : roots) {
            ans = ans * (1LL << (-dsu[r])) % MOD;
        }
        cout << ans << '\n';
    }
    return 0;
}
