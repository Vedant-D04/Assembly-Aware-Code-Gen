#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    
    vector<vector<int>> adj(n+1);
    for(int i=0;i<n-1;i++){
        int x,y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    
    vector<int> subtree_size(n+1,0);
    function<void(int,int)> dfs = [&](int node,int parent){
        subtree_size[node] = 1;
        for(auto &child:adj[node]){
            if(child!=parent){
                dfs(child,node);
                subtree_size[node] += subtree_size[child];
            }
        }
    };
    
    dfs(1,-1);
    
    int total_edges = n-1;
    int edges_removed_by_alice = 0;
    
    function<bool(int,int)> can_alice_win = [&](int node,int parent){
        if(subtree_size[node]==1){
            return false;
        }
        int edges_in_subtree = subtree_size[node] - 1;
        int edges_outside_subtree = total_edges - edges_in_subtree;
        
        if(edges_outside_subtree >= 1){
            return true;
        }
        return false;
    };
    
    if(can_alice_win(1,-1)){
        cout << "Alice\n";
    }else{
        cout << "Bob\n";
    }
    
    return 0;
}
