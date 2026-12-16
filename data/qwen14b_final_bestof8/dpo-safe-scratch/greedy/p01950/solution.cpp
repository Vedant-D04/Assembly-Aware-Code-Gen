#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<vector<int>> adj(n+1);
    for(int i=0;i<m;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<bool> visited(n+1,false);
    vector<int> current={1};
    visited[1]=true;
    int cnt=0;
    while(true){
        vector<int> found;
        for(auto &v:current){
            for(auto &u:adj[v]){
                if(!visited[u]){
                    visited[u]=true;
                    found.push_back(u);
                }
            }
        }
        if(found.size()==0) break;
        cnt++;
        current=found;
        if(current.size()==n) break;
    }
    if(current.size()!=n) cout << "-1\n";
    else cout << cnt << "\n";
}
