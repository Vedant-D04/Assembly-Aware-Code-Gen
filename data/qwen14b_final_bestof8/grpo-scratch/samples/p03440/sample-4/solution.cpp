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

    // If there's only one connected component, no need to add any edges
    if (numComponents == 1) {
        cout << 0 << endl;
        return 0;
    }

    // If the number of edges needed is more than the number of vertices - 1, it's impossible
    if (M >= N - 1) {
        cout << "Impossible" << endl;
        return 0;
    }

    // Calculate the minimum cost to add edges to connect all components
    long long minCost = 0;
    for (int i = 0; i < N; ++i) {
        if (componentSize[uf.find(i)] == 1) {
            minCost += a[i];
        }
    }

    // Sort the remaining vertices by their values
    vector<int> remainingVertices;
    for (int i = 0; i < N; ++i) {
        if (componentSize[uf.find(i)] > 1) {
            remainingVertices.push_back(a[i]);
        }
    }

    sort(remainingVertices.begin(), remainingVertices.end());

    // Add edges with the smallest possible cost
    for (int i = 0; i < numComponents - 1; ++i) {
        minCost += remainingVertices[i];
    }

    cout << minCost << endl;

    return 0;
}
