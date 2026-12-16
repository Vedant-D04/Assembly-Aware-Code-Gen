#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Edge {
    int u, v;
    ll w;
};

class UnionFind {
public:
    vector<int> parent;
    vector<int> rank;

    UnionFind(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int find(int u) {
        if (u != parent[u]) {
            parent[u] = find(parent[u]);
        }
        return parent[u];
    }

    void unite(int u, int v) {
        int rootU = find(u);
        int rootV = find(v);
        if (rootU != rootV) {
            if (rank[rootU] > rank[rootV]) {
                parent[rootV] = rootU;
            } else if (rank[rootU] < rank[rootV]) {
                parent[rootU] = rootV;
            } else {
                parent[rootV] = rootU;
                rank[rootU]++;
            }
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> colors(N);
    for (int& c : colors) {
        cin >> c;
    }

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].u--;
        edges[i].v--;
    }

    // Sort edges by weight
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.w < b.w;
    });

    UnionFind uf(K);
    map<pair<int, int>, ll> minWeightEdges;

    // Kruskal's algorithm to find MST of G'
    for (const Edge& e : edges) {
        int uColor = colors[e.u] ? colors[e.u] - 1 : uf.find(e.u);
        int vColor = colors[e.v] ? colors[e.v] - 1 : uf.find(e.v);

        if (uColor == vColor) continue;

        pair<int, int> edge = minmax(uColor, vColor);
        if (!minWeightEdges.count(edge)) {
            minWeightEdges[edge] = e.w;
            uf.unite(uColor, vColor);
        } else {
            minWeightEdges[edge] = min(minWeightEdges[edge], e.w);
        }
    }

    // Check if all colors are connected
    int root = uf.find(0);
    for (int i = 1; i < K; ++i) {
        if (uf.find(i) != root) {
            cout << "-1\n";
            return 0;
        }
    }

    // Calculate the total weight of the MST of G'
    ll totalWeight = 0;
    for (const auto& [edge, weight] : minWeightEdges) {
        totalWeight += weight;
    }

    cout << totalWeight << "\n";

    return 0;
}
