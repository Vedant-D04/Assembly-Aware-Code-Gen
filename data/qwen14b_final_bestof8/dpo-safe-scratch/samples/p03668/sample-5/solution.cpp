#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> adj[n+1];
    for(int i=0;i<n-1;++i){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    queue<int> q;
    bool vis[n+1]={false};
    q.push(1);
    vis[1]=true;
    while(!q.empty()){
        int node = q.front();
        q.pop();
        for(auto &child:adj[node]){
            if(!vis[child]){
                q.push(child);
                vis[child]=true;
            }
        }
    }
    int leaf_count=0;
    for(int i=1;i<=n;++i){
        if(adj[i].size()==1 && i!=1){
            leaf_count++;
        }
    }
    if(leaf_count%2==1){
        cout << "Alice" << "\n";
    }
    else{
        cout << "Bob" << "\n";
    }
}
