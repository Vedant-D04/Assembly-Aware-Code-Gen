#include <climits>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<vector<int>> dist(n, vector<int>(n));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin >> dist[i][j];
        }
    }
    
    // Check for triangle inequality
    for(int k=0;k<n;k++){
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(dist[i][k] + dist[k][j] < dist[i][j]){
                    cout << "-1\n";
                    return 0;
                }
            }
        }
    }
    
    // Calculate the minimum spanning tree using Prim's algorithm
    vector<bool> visited(n, false);
    vector<int> key(n, INT_MAX);
    vector<int> parent(n, -1);
    key[0] = 0;
    
    for(int count = 0; count < n - 1; ++count){
        int u = -1;
        for(int v = 0; v < n; ++v){
            if(!visited[v] && (u == -1 || key[v] < key[u])){
                u = v;
            }
        }
        
        visited[u] = true;
        
        for(int v = 0; v < n; ++v){
            if(dist[u][v] && !visited[v] && dist[u][v] < key[v]){
                key[v] = dist[u][v];
                parent[v] = u;
            }
        }
    }
    
    long long min_cost = 0;
    for(int i = 1; i < n; ++i){
        min_cost += dist[i][parent[i]];
    }
    
    cout << min_cost << "\n";
    return 0;
}
