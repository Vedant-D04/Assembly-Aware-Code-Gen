#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

struct UnionFind {
    vector<int> parent;
    vector<int> rank;

    UnionFind(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    bool unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX == rootY) return false;
        if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            parent[rootX] = rootY;
            if (rank[rootX] == rank[rootY]) {
                rank[rootY]++;
            }
        }
        return true;
    }
};

struct Edge {
    int u, v, weight;
};

bool compareEdges(const Edge& e1, const Edge& e2) {
    return e1.weight < e2.weight;
}

int main() {
    int N, M, K;
    cin >> N >> M >> K;
    vector<int> colors(N);
    for (int i = 0; i < N; ++i) {
        cin >> colors[i];
    }
    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;
        edges[i].u--;
        edges[i].v--;
    }

    vector<vector<pair<int, int>>> adj(K);
    for (const auto& edge : edges) {
        int colorU = colors[edge.u] - 1;
        int colorV = colors[edge.v] - 1;
        if (colorU >= 0 && colorV >= 0) {
            if (colorU != colorV) {
                adj[colorU].emplace_back(colorV, edge.weight);
                adj[colorV].emplace_back(colorU, edge.weight);
            }
        }
    }

    vector<Edge> coloredEdges;
    for (int i = 0; i < N; ++i) {
        if (colors[i] == 0) {
            for (int j = 0; j < K; ++j) {
                coloredEdges.emplace_back(i, j, 0);
            }
        }
    }
    for (const auto& edge : edges) {
        int colorU = colors[edge.u] - 1;
        int colorV = colors[edge.v] - 1;
        if (colorU == -1) {
            coloredEdges.emplace_back(edge.u, colorV + N, edge.weight);
            coloredEdges.emplace_back(colorV + N, edge.u, edge.weight);
        } else if (colorV == -1) {
            coloredEdges.emplace_back(edge.v, colorU + N, edge.weight);
            coloredEdges.emplace_back(colorU + N, edge.v, edge.weight);
        }
    }

    sort(coloredEdges.begin(), coloredEdges.end(), compareEdges);

    UnionFind uf(2 * N);
    long long mstWeight = 0;
    int edgesUsed = 0;

    for (const auto& edge : coloredEdges) {
        if (uf.unite(edge.u, edge.v)) {
            mstWeight += edge.weight;
            edgesUsed++;
            if (edgesUsed == N - 1) break;
        }
    }

    if (edgesUsed != N - 1) {
        cout << -1 << endl;
    } else {
        cout << mstWeight << endl;
    }

    return 0;
}
