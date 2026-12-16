#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

struct UnionFind {
    vector<int> parent;
    vector<int> rank;

    UnionFind(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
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

        unordered_set<int> unique_roots;
        for (int i = 0; i < N; ++i) {
            unique_roots.insert(uf.find(i));
        }

        int num_components = unique_roots.size();
        long long result = 1;
        for (int i = 0; i < num_components; ++i) {
            result = (result * 2) % MOD;
        }

        cout << result << '\n';
    }

    return 0;
}
