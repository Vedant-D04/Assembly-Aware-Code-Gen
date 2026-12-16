#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

struct UnionFind {
    vector<int> parent;
    UnionFind(int n) : parent(n) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    void unite(int x, int y) {
        x = find(x), y = find(y);
        if (x != y) parent[x] = y;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    while (cin >> n >> m && n && m) {
        UnionFind uf(n);
        for (int i = 0; i < m; ++i) {
            int a, b;
            cin >> a >> b;
            --a, --b;
            uf.unite(a, b);
        }
        unordered_map<int, int> cnt;
        for (int i = 0; i < n; ++i) {
            cnt[uf.find(i)]++;
        }
        int result = 1;
        for (auto& [_, size] : cnt) {
            result = 1LL * result * (1 << size) % MOD;
        }
        cout << result << '\n';
    }
    return 0;
}
