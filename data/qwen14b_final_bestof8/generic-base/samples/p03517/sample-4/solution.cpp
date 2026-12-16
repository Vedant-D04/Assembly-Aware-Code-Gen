#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Edge {
    int u, v, weight;
};

int find(vector<int> &parent, int i) {
    if (parent[i] == -1) return i;
    return parent[i] = find(parent, parent[i]);
}

void union_sets(vector<int> &parent, vector<int> &rank, int x, int y) {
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> colors(N);
    for (auto &color : colors) cin >> color;

    vector<Edge> edges(M);
    for (auto &edge : edges) cin >> edge.u >> edge.v >> edge.weight;

    // Filter out edges where both vertices are already colored the same
    vector<Edge> filtered_edges;
    for (const auto &edge : edges) {
        int u_color = colors[edge.u - 1];
        int v_color = colors[edge.v - 1];
        if (u_color == 0 || v_color == 0 || u_color != v_color) {
            filtered_edges.push_back(edge);
        }
    }

    // Union-Find for coloring vertices
    vector<int> parent(K + 1, -1);
    vector<int> rank(K + 1, 0);
    int colored_components = 0;

    for (int i = 0; i < N; ++i) {
        if (colors[i] != 0) {
            int root = find(parent, colors[i]);
            if (root == colors[i]) {
                colored_components++;
            }
        }
    }

    // Kruskal's algorithm to find MST
    sort(filtered_edges.begin(), filtered_edges.end(), [](const Edge &a, const Edge &b) {
        return a.weight < b.weight;
    });

    long long mst_weight = 0;
    int edges_in_mst = 0;
    vector<pair<int, int>> mst_edges;

    for (const auto &edge : filtered_edges) {
        int u_color = colors[edge.u - 1];
        int v_color = colors[edge.v - 1];

        if (u_color == 0) {
            u_color = find(parent, v_color);
            if (u_color == -1) {
                u_color = ++colored_components;
                parent[u_color] = u_color;
            }
            colors[edge.u - 1] = u_color;
        }
        if (v_color == 0) {
            v_color = find(parent, u_color);
            if (v_color == -1) {
                v_color = ++colored_components;
                parent[v_color] = v_color;
            }
            colors[edge.v - 1] = v_color;
        }

        int rootU = find(parent, u_color);
        int rootV = find(parent, v_color);

        if (rootU != rootV) {
            union_sets(parent, rank, rootU, rootV);
            mst_weight += edge.weight;
            edges_in_mst++;
            mst_edges.emplace_back(u_color, v_color);
        }
    }

    // Check if all components are connected
    if (colored_components < K) {
        cout << -1 << endl;
    } else {
        cout << mst_weight << endl;
    }

    return 0;
}
