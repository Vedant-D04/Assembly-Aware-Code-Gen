#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Edge {
    int u, v, w;
};

bool compareEdges(const Edge &e1, const Edge &e2) {
    return e1.w < e2.w;
}

int find(vector<int> &parent, int i) {
    if (parent[i] == -1) return i;
    return parent[i] = find(parent, parent[i]);
}

void unionSet(vector<int> &parent, vector<int> &rank, int x, int y) {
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
    cin.tie(0);
    
    int N, M, K;
    cin >> N >> M >> K;
    
    vector<int> colors(N);
    for (int i = 0; i < N; ++i) {
        cin >> colors[i];
    }
    
    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].u--;
        edges[i].v--;
    }
    
    sort(edges.begin(), edges.end(), compareEdges);
    
    vector<vector<pair<int, int>>> colorGraph(K);
    vector<int> colorCount(K, 0);
    
    for (const auto &edge : edges) {
        int uColor = colors[edge.u] ? colors[edge.u] - 1 : -1;
        int vColor = colors[edge.v] ? colors[edge.v] - 1 : -1;
        
        if (uColor != -1 && vColor != -1 && uColor != vColor) {
            colorGraph[uColor].emplace_back(vColor, edge.w);
            colorGraph[vColor].emplace_back(uColor, edge.w);
        }
    }
    
    long long minCost = 0;
    vector<int> parent(K, -1);
    vector<int> rank(K, 0);
    
    for (int i = 0; i < K; ++i) {
        for (const auto &[neighbor, weight] : colorGraph[i]) {
            int rootU = find(parent, i);
            int rootV = find(parent, neighbor);
            
            if (rootU != rootV) {
                unionSet(parent, rank, rootU, rootV);
                minCost += weight;
            }
        }
    }
    
    for (int i = 0; i < K; ++i) {
        if (find(parent, i) != find(parent, 0)) {
            cout << -1 << endl;
            return 0;
        }
    }
    
    cout << minCost << endl;
    
    return 0;
}
