#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    vector<vector<int>> adj(N+1);
    vector<bool> visited(N+1, false);
    
    for(int i=0; i<M; ++i){
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    
    int black_cells = M;
    
    function<void(int)> dfs = [&](int node){
        if(visited[node]) return;
        visited[node] = true;
        for(auto &neighbor : adj[node]){
            dfs(neighbor);
        }
    };
    
    for(int i=1; i<=N; ++i){
        if(!visited[i]){
            dfs(i);
            ++black_cells;
        }
    }
    
    cout << black_cells << "\n";
}
