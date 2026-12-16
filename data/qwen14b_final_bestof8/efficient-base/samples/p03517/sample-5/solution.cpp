#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Edge {
    int u, v;
    ll w;
};

int find(int x, vector<int> &parent) {
    if (parent[x] != x)
        parent[x] = find(parent[x], parent);
    return parent[x];
}

void union_set(int x, int y, vector<int> &parent, vector<int> &rank) {
    int rootX = find(x, parent);
    int rootY = find(y, parent);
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

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> colors(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        cin >> colors[i];
    }

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    // Collect edges based on their color pairs
    map<pair<int, int>, vector<Edge>> colored_edges;
    for (const auto& edge : edges) {
        int color_u = colors[edge.u];
        int color_v = colors[edge.v];
        if (color_u == 0 || color_v == 0) continue;
        if (color_u > color_v) swap(color_u, color_v);
        colored_edges[{color_u, color_v}].push_back(edge);
    }

    // Kruskal's algorithm for finding the MST
    ll total_weight = 0;
    int num_edges = 0;

    for (auto& [colors_pair, edges] : colored_edges) {
        vector<int> parent(K + 1);
        vector<int> rank(K + 1, 0);
        for (int i = 1; i <= K; ++i) parent[i] = i;

        sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
            return a.w < b.w;
        });

        for (const auto& edge : edges) {
            int rootU = find(edge.u, parent);
            int rootV = find(edge.v, parent);
            if (rootU != rootV) {
                union_set(rootU, rootV, parent, rank);
                total_weight += edge.w;
                ++num_edges;
            }
        }
    }

    // Check if the MST covers all colors
    int components = 0;
    for (int i = 1; i <= K; ++i) {
        if (find(i, parent) == i) ++components;
    }

    if (components > 1) {
        cout << "-1\n";
    } else {
        cout << total_weight << "\n";
    }

    return 0;
}
