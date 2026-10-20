#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Edge {
    int to;
    int weight;
};

int bfs(const vector<vector<Edge>>& graph, int start) {
    vector<int> dist(graph.size(), -1);
    queue<int> q;
    q.push(start);
    dist[start] = 0;
    
    int farthest_node = start;
    int max_dist = 0;
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        
        for (const auto& edge : graph[u]) {
            int v = edge.to;
            int w = edge.weight;
            
            if (dist[v] == -1) {
                dist[v] = dist[u] + w;
                q.push(v);
                
                if (dist[v] > max_dist) {
                    max_dist = dist[v];
                    farthest_node = v;
                }
            }
        }
    }
    
    return farthest_node;
}

int main() {
    int n;
    cin >> n;
    
    vector<vector<Edge>> graph(n);
    
    for (int i = 0; i < n - 1; ++i) {
        int s, t, w;
        cin >> s >> t >> w;
        graph[s].push_back({t, w});
        graph[t].push_back({s, w});
    }
    
    int first_farthest = bfs(graph, 0);
    int diameter = bfs(graph, first_farthest);
    
    cout << diameter << endl;
    
    return 0;
}
