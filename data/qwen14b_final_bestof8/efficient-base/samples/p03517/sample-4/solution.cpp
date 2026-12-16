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
    for (int i = 0; i < N; ++i) {
        cin >> colors[i];
    }
    
    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;
        edges[i].u--;
        edges[i].v--;
    }
    
    vector<vector<pair<int, int>>> adj(N);
    for (const auto &edge : edges) {
        adj[edge.u].emplace_back(edge.v, edge.weight);
        adj[edge.v].emplace_back(edge.u, edge.weight);
    }
    
    vector<int> color_count(K + 1, 0);
    for (int i = 0; i < N; ++i) {
        if (colors[i] != 0) {
            color_count[colors[i]]++;
        }
    }
    
    long long total_weight = 0;
    vector<int> parent(K + 1, -1);
    vector<int> rank(K + 1, 0);
    
    for (int i = 0; i < N; ++i) {
        if (colors[i] == 0) {
            for (const auto &[neighbor, weight] : adj[i]) {
                if (colors[neighbor] != 0) {
                    int u = colors[neighbor];
                    int v = K + 1; // dummy node for uncolored vertices
                    int rootU = find(parent, u);
                    int rootV = find(parent, v);
                    
                    if (rootU != rootV) {
                        union_sets(parent, rank, rootU, rootV);
                        total_weight += weight;
                    }
                }
            }
        }
    }
    
    bool possible = true;
    for (int i = 1; i <= K; ++i) {
        if (color_count[i] == 0 && find(parent, i) != find(parent, K + 1)) {
            possible = false;
            break;
        }
    }
    
    if (!possible || find(parent, K + 1) == -1) {
        cout << "-1\n";
    } else {
        cout << total_weight << "\n";
    }
    
    return 0;
}
