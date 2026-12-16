#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

struct UnionFind {
    vector<int> parent, rank;
    UnionFind(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x != y) {
            if (rank[x] < rank[y]) swap(x, y);
            parent[y] = x;
            if (rank[x] == rank[y]) ++rank[x];
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N, M;
        cin >> N >> M;
        if (N == 0 && M == 0) break;

        UnionFind uf(N);
        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            uf.unite(a - 1, b - 1);
        }

        unordered_set<int> components;
        for (int i = 0; i < N; ++i) {
            components.insert(uf.find(i));
        }

        int num_components = components.size();
        long long result = 1;
        for (int i = 0; i < num_components; ++i) {
            result = (result * 2) % MOD;
        }

        cout << result << '\n';
    }

    return 0;
}
