#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct UnionFind {
    vector<int> parent;
    vector<int> rank;

    UnionFind(int n) : parent(n), rank(n, 0) {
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
            if (rank[rootU] > rank[rootV]) {
                parent[rootV] = rootU;
            } else {
                parent[rootU] = rootV;
                if (rank[rootU] == rank[rootV]) {
                    ++rank[rootV];
                }
            }
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    UnionFind uf(N);
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        uf.unite(x, y);
    }

    // Count the number of connected components
    vector<int> componentSize(N, 0);
    for (int i = 0; i < N; ++i) {
        componentSize[uf.find(i)]++;
    }

    int numComponents = 0;
    for (int size : componentSize) {
        if (size > 0) {
            ++numComponents;
        }
    }

    // If there's only one component, the graph is already connected
    if (numComponents <= 1) {
        cout << "0\n";
        return 0;
    }

    // We need to connect numComponents - 1 components
    int edgesNeeded = numComponents - 1;
    long long minCost = 0;

    // Use a priority queue to always get the minimum cost edge
    vector<pair<int, int>> edges;
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            if (uf.find(i) != uf.find(j)) {
                edges.emplace_back(a[i] + a[j], i);
            }
        }
    }

    sort(edges.begin(), edges.end());

    int addedEdges = 0;
    for (const auto& edge : edges) {
        int cost = edge.first;
        int u = edge.second;
        for (int v = u + 1; v < N; ++v) {
            if (uf.find(u) != uf.find(v)) {
                minCost += cost;
                uf.unite(u, v);
                ++addedEdges;
                if (addedEdges == edgesNeeded) {
                    break;
                }
            }
        }
        if (addedEdges == edgesNeeded) {
            break;
        }
    }

    if (addedEdges == edgesNeeded) {
        cout << minCost << '\n';
    } else {
        cout << "Impossible\n";
    }

    return 0;
}
