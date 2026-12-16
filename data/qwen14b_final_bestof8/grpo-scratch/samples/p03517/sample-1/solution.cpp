#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct UnionFind {
    vector<int> parent, rank;
    UnionFind(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return;
        if (rank[x] < rank[y]) swap(x, y);
        parent[y] = x;
        if (rank[x] == rank[y]) rank[x]++;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> colors(N);
    for (int &c : colors) cin >> c;

    vector<tuple<int, int, int>> edges(M);
    for (int i = 0; i < M; ++i) {
        int a, b, w;
        cin >> a >> b >> w;
        edges[i] = {w, a - 1, b - 1};
    }

    // Sort edges by weight
    sort(edges.begin(), edges.end());

    UnionFind uf(K);
    vector<ll> color_weight(K, 0);
    vector<int> color_size(K, 0);

    ll mst_weight = 0;
    int num_edges = 0;

    for (const auto &[w, a, b] : edges) {
        int ca = colors[a] ? colors[a] - 1 : uf.find(colors[a] - 1);
        int cb = colors[b] ? colors[b] - 1 : uf.find(colors[b] - 1);

        if (ca == cb) continue;

        if (colors[a] == 0 && colors[b] == 0) {
            uf.unite(ca, cb);
            color_weight[uf.find(ca)] += w;
            color_size[uf.find(ca)]++;
        } else if (colors[a] == 0 || colors[b] == 0) {
            int uncolored = colors[a] == 0 ? a : b;
            int colored = colors[a] != 0 ? a : b;
            int c = colors[colored] - 1;
            if (uf.find(c) != uf.find(ca)) {
                uf.unite(ca, uf.find(c));
                color_weight[uf.find(ca)] += w;
                color_size[uf.find(ca)]++;
            }
        } else {
            if (uf.find(ca) != uf.find(cb)) {
                uf.unite(ca, cb);
                color_weight[uf.find(ca)] += w;
                color_size[uf.find(ca)]++;
            }
        }

        mst_weight += w;
        num_edges++;

        // Check if we have enough edges to form a spanning tree
        if (num_edges >= K - 1) break;
    }

    // Check if we have a valid spanning tree
    int components = 0;
    for (int i = 0; i < K; ++i) {
        if (color_size[uf.find(i)] > 0) components++;
    }

    if (components < K - 1) {
        cout << -1 << '\n';
    } else {
        cout << mst_weight << '\n';
    }

    return 0;
}
