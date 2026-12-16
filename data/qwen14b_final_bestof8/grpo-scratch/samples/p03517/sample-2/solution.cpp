#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

struct DSU {
    vector<int> parent, rank;
    DSU(int n) : parent(n), rank(n, 1) {
        iota(begin(parent), end(parent), 0);
    }
    int find(int x) {
        return parent[x] == x ? x : (parent[x] = find(parent[x]));
    }
    void unite(int x, int y) {
        x = find(x), y = find(y);
        if (x != y) {
            if (rank[x] < rank[y]) swap(x, y);
            parent[y] = x;
            rank[x] += rank[y];
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;
    vector<int> c(N);
    for (int &ci : c) cin >> ci;

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        --edges[i].u; --edges[i].v; // Convert to 0-based indexing
    }

    // Collect all unique colors
    set<int> colors;
    for (int ci : c) if (ci > 0) colors.insert(ci);
    int color_count = colors.size();

    // If there are fewer than K unique colors, it's impossible to form a connected graph
    if (color_count < K) {
        cout << -1 << '\n';
        return 0;
    }

    // Map colors to indices
    unordered_map<int, int> color_to_index;
    int idx = 0;
    for (int color : colors) color_to_index[color] = idx++;

    // Create edges for G'
    vector<Edge> edges_prime;
    for (const Edge &e : edges) {
        int cu = c[e.u], cv = c[e.v];
        if (cu > 0 && cv > 0 && cu != cv) {
            edges_prime.push_back({color_to_index[cu], color_to_index[cv], e.w});
        } else if (cu == 0 && cv > 0) {
            for (int k = 1; k <= K; ++k) {
                if (k != cv) {
                    edges_prime.push_back({color_to_index[k], color_to_index[cv], e.w});
                }
            }
        } else if (cv == 0 && cu > 0) {
            for (int k = 1; k <= K; ++k) {
                if (k != cu) {
                    edges_prime.push_back({color_to_index[cu], color_to_index[k], e.w});
                }
            }
        } else if (cu == 0 && cv == 0) {
            for (int k1 = 1; k1 <= K; ++k1) {
                for (int k2 = 1; k2 <= K; ++k2) {
                    if (k1 != k2) {
                        edges_prime.push_back({color_to_index[k1], color_to_index[k2], e.w});
                    }
                }
            }
        }
    }

    // Sort edges by weight for Kruskal's algorithm
    sort(begin(edges_prime), end(edges_prime), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });

    // Kruskal's algorithm to find MST
    DSU dsu(K);
    long long mst_sum = 0;
    int edges_used = 0;
    for (const Edge &e : edges_prime) {
        if (dsu.find(e.u) != dsu.find(e.v)) {
            dsu.unite(e.u, e.v);
            mst_sum += e.w;
            ++edges_used;
        }
        if (edges_used == K - 1) break;
    }

    // If we didn't use K-1 edges, the graph is not connected
    if (edges_used < K - 1) {
        cout << -1 << '\n';
    } else {
        cout << mst_sum << '\n';
    }

    return 0;
}
