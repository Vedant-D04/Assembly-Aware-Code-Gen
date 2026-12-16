#include <iostream>
#include <vector>
#include <queue>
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
    priority_queue<Edge, vector<Edge>, decltype(cmp)> pq(cmp);
    
    for (const auto& edge : edges) {
        pq.push(edge);
    }
    
    vector<bool> visited(n, false);
    long long totalCost = 0;
    int components = n;
    
    while (!pq.empty()) {
        Edge edge = pq.top();
        pq.pop();
        
        if (visited[edge.u] || visited[edge.v])
            continue;
        
        visited[edge.u] = true;
        visited[edge.v] = true;
        totalCost += edge.cost;
        components--;
        
        for (const auto& neighbor : edges) {
            if (neighbor.u == edge.u && !visited[neighbor.v]) {
                pq.push(neighbor);
            }
            if (neighbor.v == edge.u && !visited[neighbor.v]) {
                pq.push(neighbor);
            }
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
