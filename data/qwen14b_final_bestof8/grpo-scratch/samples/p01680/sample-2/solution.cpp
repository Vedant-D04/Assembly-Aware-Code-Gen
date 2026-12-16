#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1000000007;

struct UnionFind {
    vector<int> parent;
    vector<int> size;

    UnionFind(int n) : parent(n), size(n, 1) {
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int find(int u) {
        if (parent[u] != u) {
            parent[u] = find(parent[u]);
        }
        return parent[u];
    }

    void unite(int u, int v) {
        int rootU = find(u);
        int rootV = find(v);
        if (rootU != rootV) {
            if (size[rootU] < size[rootV]) {
                swap(rootU, rootV);
            }
            parent[rootV] = rootU;
            size[rootU] += size[rootV];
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

        vector<bool> visited(N, false);
        long long result = 0;
        for (int i = 0; i < N; ++i) {
            int root = uf.find(i);
            if (!visited[root]) {
                visited[root] = true;
                int componentSize = uf.size[root];
                long long componentCount = 1LL << componentSize;
                result = (result + componentCount) % MOD;
            }
        }

        cout << result << '\n';
    }

    return 0;
}
