#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    vector<vector<int>> adj(N+1);
    for(int i=0;i<M;i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }
    
    int S, T;
    cin >> S >> T;
    
    // Check if T is reachable from S in 3 steps
    bool canReach = false;
    for(auto &next : adj[S]){
        for(auto &next2 : adj[next]){
            for(auto &next3 : adj[next2]){
                if(next3 == T){
                    canReach = true;
                    break;
                }
            }
            if(canReach) break;
        }
        if(canReach) break;
    }
    
    if(!canReach){
        cout << "-1\n";
        return 0;
    }
    
    // BFS to find the shortest path length from S to T
    queue<pair<int, int>> q;
    vector<bool> visited(N+1, false);
    q.push({S, 0});
    visited[S] = true;
    
    while(!q.empty()){
        auto [node, dist] = q.front();
        q.pop();
        
        if(node == T){
            cout << dist/3 << "\n";
            return 0;
        }
        
        for(auto &next : adj[node]){
            if(!visited[next]){
                visited[next] = true;
                q.push({next, dist+1});
            }
        }
    }
    
    // If we reach here, it means T is not reachable from S
    cout << "-1\n";
    return 0;
}
