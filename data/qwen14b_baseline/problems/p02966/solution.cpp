#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

const int INF = INT_MAX;

struct Edge {
    int to, weight, cost;
};

int main() {
    int N;
    cin >> N;
    
    vector<vector<Edge>> graph(N);
    vector<vector<int>> A(N, vector<int>(N));
    
    // Read the initial edges and the cost matrix
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cin >> A[i][j];
            if (i != j) {
                int weight = (i < j) ? -1 : 1;
                graph[i].push_back({j, weight, A[i][j]});
            }
        }
    }
    
    // Bellman-Ford to detect negative cycles
    vector<long long> dist(N, 0);
    vector<bool> inQueue(N, false);
    queue<int> q;
    
    for (int i = 0; i < N; ++i) {
        q.push(i);
        inQueue[i] = true;
    }
    
    int iteration = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        inQueue[u] = false;
        
        for (const auto& edge : graph[u]) {
            int v = edge.to;
            int weight = edge.weight;
            int cost = edge.cost;
            
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                
                if (!inQueue[v]) {
                    q.push(v);
                    inQueue[v] = true;
                }
            }
        }
        
        iteration++;
        if (iteration >= N * (N - 1)) {
            cout << -1 << endl; // Negative cycle detected
            return 0;
        }
    }
    
    // Dijkstra to find the minimum cost to remove edges
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    vector<long long> minCost(N, INF);
    vector<bool> visited(N, false);
    
    for (int i = 0; i < N; ++i) {
        pq.push({0, i});
        minCost[i] = 0;
    }
    
    while (!pq.empty()) {
        long long cost = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        
        if (visited[u]) continue;
        visited[u] = true;
        
        for (const auto& edge : graph[u]) {
            int v = edge.to;
            int weight = edge.weight;
            int costToRemove = edge.cost;
            
            if (minCost[u] + costToRemove < minCost[v]) {
                minCost[v] = minCost[u] + costToRemove;
                pq.push({minCost[v], v});
            }
        }
    }
    
    long long result = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (i != j && A[i][j] > 0) {
                result += A[i][j];
            }
        }
    }
    
    for (int i = 0; i < N; ++i) {
        result -= minCost[i];
    }
    
    cout << result << endl;
    
    return 0;
}
