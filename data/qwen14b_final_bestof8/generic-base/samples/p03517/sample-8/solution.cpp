#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

int find(vector<int>& parent, int i) {
    if (parent[i] == -1) return i;
    return parent[i] = find(parent, parent[i]);
}

void union_sets(vector<int>& parent, vector<int>& rank, int x, int y) {
    int rootX = find(parent, x);
    int rootY = find(parent, y);
    if (rootX != rootY) {
        if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
}

long long kruskal(int N, int K, vector<Edge>& edges, vector<int>& colors) {
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });

    vector<int> parent(N + 1, -1);
    vector<int> rank(N + 1, 0);
    vector<int> color_count(K + 1, 0);

    for (int i = 1; i <= N; ++i) {
        if (colors[i] != 0) {
            color_count[colors[i]]++;
        }
    }

    long long total_cost = 0;
    int used_edges = 0;

    for (const auto& edge : edges) {
        if (colors[edge.u] != 0 && colors[edge.u] == colors[edge.v]) continue;

        int color_u = colors[edge.u] ? colors[edge.u] : ++color_count[colors[edge.u]];
        int color_v = colors[edge.v] ? colors[edge.v] : ++color_count[colors[edge.v]];

        int rootU = find(parent, color_u);
        int rootV = find(parent, color_v);

        if (rootU != rootV) {
            union_sets(parent, rank, rootU, rootV);
            total_cost += edge.w;
            used_edges++;
        }
    }

    if (used_edges < K - 1) return -1;
    return total_cost;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> colors(N + 1, 0);
    for (int i = 1; i <= N; ++i) cin >> colors[i];

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    long long result = kruskal(N, K, edges, colors);
    cout << result << '\n';

    return 0;
}
