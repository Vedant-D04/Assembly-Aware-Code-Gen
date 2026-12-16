#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Edge {
    int u, v, weight;
};

bool compareEdges(const Edge& e1, const Edge& e2) {
    return e1.weight < e2.weight;
}

int find(int parent[], int i) {
    if (parent[i] == -1)
        return i;
    return find(parent, parent[i]);
}

void unionSet(int parent[], int rank[], int x, int y) {
    int rootX = find(parent, x);
    int rootY = find(parent, y);

    if (rootX != rootY) {
        if (rank[rootX] > rank[rootY])
            parent[rootY] = rootX;
        else if (rank[rootX] < rank[rootY])
            parent[rootX] = rootY;
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
}

int kruskal(int n, int m, vector<Edge>& edges) {
    sort(edges.begin(), edges.end(), compareEdges);

    int parent[n];
    int rank[n];
    for (int i = 0; i < n; ++i) {
        parent[i] = -1;
        rank[i] = 0;
    }

    int minCost = 0;
    int edgeCount = 0;
    for (const auto& edge : edges) {
        int u = edge.u;
        int v = edge.v;
        int weight = edge.weight;

        int rootU = find(parent, u);
        int rootV = find(parent, v);

        if (rootU != rootV) {
            unionSet(parent, rank, rootU, rootV);
            minCost += weight;
            edgeCount++;
        }

        if (edgeCount == n - 1)
            break;
    }

    return edgeCount == n - 1 ? minCost : -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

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

    // Create new graph G'
    vector<Edge> newEdges;
    for (const auto& edge : edges) {
        int colorU = colors[edge.u] == 0 ? -1 : colors[edge.u] - 1;
        int colorV = colors[edge.v] == 0 ? -1 : colors[edge.v] - 1;

        if (colorU >= 0 && colorV >= 0) {
            newEdges.push_back({colorU, colorV, edge.weight});
        }
    }

    // Add edges for unpainted vertices
    for (int i = 0; i < N; ++i) {
        if (colors[i] == 0) {
            for (int j = 0; j < K; ++j) {
                newEdges.push_back({j, i, 0});
            }
        }
    }

    int result = kruskal(K, newEdges.size(), newEdges);
    cout << result << "\n";

    return 0;
}
