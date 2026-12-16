#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

struct DSU {
    vector<int> parent, size;

    DSU(int n) {
        parent.resize(n);
        size.resize(n, 1);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int find(int u) {
        if (parent[u] == u) return u;
        return parent[u] = find(parent[u]);
    }

    void merge(int u, int v) {
        int pu = find(u), pv = find(v);
        if (pu == pv) return;
        if (size[pu] > size[pv]) {
            swap(pu, pv);
        }
        parent[pu] = pv;
        size[pv] += size[pu];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    while (cin >> N >> M && (N || M)) {
        DSU dsu(N);
        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            dsu.merge(a - 1, b - 1);
        }

        unordered_map<int, int> component_sizes;
        for (int i = 0; i < N; ++i) {
            component_sizes[dsu.find(i)]++;
        }

        long long result = 1;
        for (const auto& [_, size] : component_sizes) {
            result = (result * (1LL << size)) % MOD;
        }

        cout << result << "\n";
    }

    return 0;
}
