#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>

using namespace std;

// Define the Edge structure
struct Edge {
    int u, v;
    long long cost;
};

// Comparator for the priority queue
bool cmp(const Edge& e1, const Edge& e2) {
    return e1.cost < e2.cost;
}

// Function to find the minimum cost to connect all vertices
long long minCostConnectVertices(int n, vector<Edge>& edges) {
    // Create a priority queue based on the cost of each edge
    priority_queue<Edge, vector<Edge>, decltype(cmp)> pq(cmp);
    
    // Initialize a set to keep track of visited vertices
    unordered_set<int> visited;
    
    // Add all edges to the priority queue
    for (const auto& edge : edges) {
        pq.push(edge);
    }
    
    // Initialize variables to keep track of the total cost and the number of components
    long long totalCost = 0;
    int components = n;
    
    // Process edges until all vertices are connected
    while (!pq.empty()) {
        Edge edge = pq.top();
        pq.pop();
        
        // If the current edge connects two unconnected components, add it to the total cost
        if (!visited.count(edge.u) && !visited.count(edge.v)) {
            visited.insert(edge.u);
            visited.insert(edge.v);
            totalCost += edge.cost;
            components--;
        }
    }
    
    // Return the total cost if all vertices are connected, otherwise return -1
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
