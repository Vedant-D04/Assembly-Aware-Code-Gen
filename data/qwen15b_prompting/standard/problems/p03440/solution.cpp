#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int u, v;
    long long cost;
};

bool cmp(const Edge& e1, const Edge& e2) {
    return e1.cost < e2.cost;
}

long long minCostConnectVertices(int n, vector<Edge>& edges) {
    sort(edges.begin(), edges.end(), cmp);
    
    vector<int> parent(n, -1);
    vector<long long> rank(n, 0);
    
    function<int(int)> find = [&](int x) {
        if (parent[x] == -1)
            return x;
        return parent[x] = find(parent[x]);
    };
    
    function<void(int, int, long long)> unionSet = [&](int x, int y, long long cost) {
        int rootX = find(x);
        int rootY = find(y);
        
        if (rootX != rootY) {
            if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
                rank[rootX] += rank[rootY];
            } else {
                parent[rootX] = rootY;
                rank[rootY] += rank[rootX];
            }
            return;
        }
        return;
    };
    
    long long totalCost = 0;
    int components = n;
    
    for (const auto& edge : edges) {
        int u = edge.u;
        int v = edge.v;
        long long cost = edge.cost;
        
        if (find(u) != find(v)) {
            unionSet(u, v, cost);
            totalCost += cost;
            components--;
        }
    }
    
    return components == 1 ? totalCost : -1;
}

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].cost;
    }
    
    long long result = minCostConnectVertices(n, edges);
    cout << (result == -1 ? "Impossible" : to_string(result));
    
    return 0;
}
