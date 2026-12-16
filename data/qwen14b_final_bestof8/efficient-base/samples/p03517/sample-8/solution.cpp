#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

int find(vector<int>& parent, int i) {
    if (parent[i] == -1)
        return i;
    return parent[i] = find(parent, parent[i]);
}

void union_sets(vector<int>& parent, int a, int b) {
    int rootA = find(parent, a);
    int rootB = find(parent, b);
    if (rootA != rootB)
        parent[rootA] = rootB;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> colors(N);
    for (int& color : colors)
        cin >> color;

    vector<Edge> edges(M);
    for (auto& edge : edges)
        cin >> edge.u >> edge.v >> edge.w;

    // Group edges by their colors
    vector<vector<Edge>> color_edges(K + 1);
    for (const auto& edge : edges) {
        int u_color = colors[edge.u - 1];
        int v_color = colors[edge.v - 1];
        if (u_color == 0 || v_color == 0) {
            if (u_color == 0 && v_color == 0) {
                color_edges[0].push_back(edge);
            } else {
                color_edges[u_color ? u_color : v_color].push_back(edge);
            }
        } else {
            color_edges[min(u_color, v_color)].push_back({u_color, v_color, edge.w});
        }
    }

    // Kruskal's algorithm to find MST for each color group
    vector<long long> mst_weights(K + 1, 0);
    for (int color = 0; color <= K; ++color) {
        vector<int> parent(K + 1, -1);
        long long total_weight = 0;
        sort(color_edges[color].begin(), color_edges[color].end(), [](const Edge& a, const Edge& b) {
            return a.w < b.w;
        });

        for (const auto& edge : color_edges[color]) {
            int rootU = find(parent, edge.u);
            int rootV = find(parent, edge.v);
            if (rootU != rootV) {
                union_sets(parent, rootU, rootV);
                total_weight += edge.w;
            }
        }

        if (color == 0) {
            // Check if all colors are connected
            int root = find(parent, 1);
            for (int i = 2; i <= K; ++i) {
                if (find(parent, i) != root) {
                    cout << "-1\n";
                    return 0;
                }
            }
        }
        mst_weights[color] = total_weight;
    }

    // Sum up the weights of MSTs for each color group
    long long result = accumulate(mst_weights.begin(), mst_weights.end(), 0LL);
    cout << result << "\n";

    return 0;
}
