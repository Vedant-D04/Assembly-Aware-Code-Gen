#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to find the root of a vertex using path compression
int find(vector<int>& parent, int vertex) {
    if (parent[vertex] == -1) return vertex;
    return parent[vertex] = find(parent, parent[vertex]);
}

// Function to union two sets
void unionSets(vector<int>& parent, vector<int>& rank, int x, int y) {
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
    int N, M;
    cin >> N >> M;
    
    vector<long long> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    vector<int> parent(N, -1);
    vector<int> rank(N, 0);
    
    vector<pair<long long, pair<int, int>>> edges;
    
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        unionSets(parent, rank, x, y);
    }
    
    // Count the number of connected components
    int numComponents = 0;
    for (int i = 0; i < N; ++i) {
        if (parent[i] == -1) numComponents++;
    }
    
    // If there's only one component, the graph is already connected
    if (numComponents == 1) {
        cout << "0" << endl;
        return 0;
    }
    
    // Create all possible edges and sort them by cost
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            edges.emplace_back(a[i] + a[j], make_pair(i, j));
        }
    }
    
    sort(edges.begin(), edges.end());
    
    long long minCost = 0;
    int edgesUsed = 0;
    
    // Use Kruskal's algorithm to find the minimum spanning tree
    for (const auto& edge : edges) {
        long long cost = edge.first;
        int u = edge.second.first;
        int v = edge.second.second;
        
        if (find(parent, u) != find(parent, v)) {
            unionSets(parent, rank, u, v);
            minCost += cost;
            edgesUsed++;
        }
        
        // If we have used N-1 edges, we can stop
        if (edgesUsed == N - numComponents) break;
    }
    
    // Check if we have used N-1 edges
    if (edgesUsed == N - numComponents) {
        cout << minCost << endl;
    } else {
        cout << "Impossible" << endl;
    }
    
    return 0;
}
