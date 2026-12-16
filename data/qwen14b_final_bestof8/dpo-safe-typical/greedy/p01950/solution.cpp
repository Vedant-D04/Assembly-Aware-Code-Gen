#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> adj(n);
    for(int i = 0; i < m; ++i){
        int u, v;
        cin >> u >> v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    vector<int> visited(n, 0);
    vector<int> current = {0};
    visited[0] = 1;
    int iterations = 0;
    
    while(true){
        vector<int> next;
        bool all_visited = true;
        
        for(int v : current){
            for(int u : adj[v]){
                if(!visited[u]){
                    visited[u] = 1;
                    next.push_back(u);
                    all_visited = false;
                }
            }
        }
        
        if(all_visited) break;
        current = move(next);
        ++iterations;
    }
    
    if(iterations >= n) cout << -1 << '\n';
    else cout << iterations << '\n';
    
    return 0;
}
