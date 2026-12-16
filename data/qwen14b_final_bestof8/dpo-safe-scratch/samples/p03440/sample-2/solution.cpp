#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<int> a(n);
    for(auto &x:a)cin >> x;
    vector<bool> vis(n,false);
    vector<vector<int>> adj(n);
    for(int i=0;i<m;++i){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        vis[u]=true;
        vis[v]=true;
    }
    long long ans=0;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
    for(int i=0;i<n;++i){
        if(!vis[i]){
            pq.push({a[i],i});
        }
    }
    while(pq.size()>1){
        auto [v1,u1] = pq.top();pq.pop();
        auto [v2,u2] = pq.top();pq.pop();
        ans+=v1+v2;
        pq.push({v1+v2,-1});
    }
    if(pq.size()==1 && pq.top().second!=-1){
        cout << "Impossible\n";
    }
    else{
        cout << ans << "\n";
    }
}
