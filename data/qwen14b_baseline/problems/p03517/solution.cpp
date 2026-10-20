#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Edge {
    int u, v;
    ll w;
};

bool compareEdges(const Edge &a, const Edge &b) {
    return a.w < b.w;
}

int find(vector<int> &parent, int i) {
    if (parent[i] == i)
        return i;
    return parent[i] = find(parent, parent[i]);
}

void unionSets(vector<int> &parent, vector<int> &rank, int x, int y) {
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

ll kruskal(vector<Edge> &edges, int n, int m) {
    vector<int> parent(n + 1), rank(n + 1, 0);
    for (int i = 1; i <= n; ++i)
        parent[i] = i;

    sort(edges.begin(), edges.end(), compareEdges);

    ll minCost = 0;
    int edgesUsed = 0;

    for (const auto &edge : edges) {
        int rootU = find(parent, edge.u);
        int rootV = find(parent, edge.v);

        if (rootU != rootV) {
            unionSets(parent, rank, rootU, rootV);
            minCost += edge.w;
            edgesUsed++;
        }

        if (edgesUsed == n - 1)
            break;
    }

    return edgesUsed == n - 1 ? minCost : -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> colors(N + 1, 0);
    for (int i = 1; i <= N; ++i)
        cin >> colors[i];

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    // Create a new graph G'
    vector<Edge> G_prime;
    for (const auto &edge : edges) {
        int color_u = colors[edge.u];
        int color_v = colors[edge.v];

        if (color_u == 0 || color_v == 0) {
            continue;
        }

        G_prime.push_back({color_u, color_v, edge.w});
    }

    // Add edges for unpainted vertices
    for (int i = 1; i <= N; ++i) {
        if (colors[i] == 0) {
            for (int j = 1; j <= K; ++j) {
                G_prime.push_back({j, colors[i], 0});
            }
        }
    }

    ll result = kruskal(G_prime, K, G_prime.size());
    cout << result << "\n";

    return 0;
}
