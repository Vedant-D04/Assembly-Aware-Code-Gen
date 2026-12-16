#include <iostream>
#include <vector>

const int MOD = 1000000007;

// Disjoint Set Union (DSU) with path compression
struct DSU {
    std::vector<int> parent, rank;
    DSU(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x != y) {
            if (rank[x] > rank[y]) parent[y] = x;
            else if (rank[x] < rank[y]) parent[x] = y;
            else {
                parent[y] = x;
                rank[x]++;
            }
        }
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, M;
    while (std::cin >> N >> M && (N || M)) {
        DSU dsu(N);
        for (int i = 0; i < M; ++i) {
            int a, b;
            std::cin >> a >> b;
            dsu.unite(a - 1, b - 1);
        }

        std::vector<bool> seen(N, false);
        int unique_components = 0;
        for (int i = 0; i < N; ++i) {
            int root = dsu.find(i);
            if (!seen[root]) {
                seen[root] = true;
                unique_components++;
            }
        }

        std::cout << unique_components % MOD << '\n';
    }

    return 0;
}
