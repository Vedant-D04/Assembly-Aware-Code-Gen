#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    
    vector<Edge> blue_edges(N-1);
    for(int i = 0; i < N-1; ++i){
        cin >> blue_edges[i].u >> blue_edges[i].v;
    }
    
    vector<Edge> red_edges(N-1);
    for(int i = 0; i < N-1; ++i){
        cin >> red_edges[i].u >> red_edges[i].v;
    }
    
    // Build the adjacency list for the blue tree
    vector<vector<int>> adj(N+1);
    for(const auto& e : blue_edges){
        adj[e.u].push_back(e.v);
        adj[e.v].push_back(e.u);
    }
    
    // Function to find the path between two nodes in the tree
    function<vector<int>(int, int)> find_path = [&](int start, int end) -> vector<int> {
        vector<bool> visited(N+1, false);
        vector<int> parent(N+1, -1);
        
        queue<int> q;
        q.push(start);
        visited[start] = true;
        
        while(!q.empty()){
            int node = q.front();
            q.pop();
            
            if(node == end){
                break;
            }
            
            for(int neighbor : adj[node]){
                if(!visited[neighbor]){
                    visited[neighbor] = true;
                    parent[neighbor] = node;
                    q.push(neighbor);
                }
            }
        }
        
        vector<int> path;
        for(int at = end; at != -1; at = parent[at]){
            path.push_back(at);
        }
        reverse(path.begin(), path.end());
        return path;
    };
    
    // Check if we can achieve the red edges
    for(const auto& red : red_edges){
        int u = red.u, v = red.v;
        vector<int> path = find_path(u, v);
        
        if(path.size() <= 2){
            continue; // Direct edge, no need to remove any blue edge
        }
        
        // Try to remove an edge from the path
        bool can_remove = false;
        for(size_t i = 1; i < path.size()-1; ++i){
            int edge_u = path[i];
            int edge_v = path[i+1];
            
            // Check if this edge is in the blue edges
            bool found = false;
            for(const auto& blue : blue_edges){
                if((blue.u == edge_u && blue.v == edge_v) || (blue.u == edge_v && blue.v == edge_u)){
                    found = true;
                    break;
                }
            }
            
            if(found){
                can_remove = true;
                break;
            }
        }
        
        if(!can_remove){
            cout << "NO\n";
            return 0;
        }
    }
    
    cout << "YES\n";
    return 0;
}
