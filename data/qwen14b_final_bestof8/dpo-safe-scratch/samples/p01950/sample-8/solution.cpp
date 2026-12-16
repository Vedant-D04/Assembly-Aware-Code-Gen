#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n,m;
    cin >> n >> m;
    vector<int> adj[n+1];
    for(int i=0;i<m;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    queue<int> q;
    vector<bool> vis(n+1,false);
    vector<bool> inque(n+1,false);
    q.push(1);
    vis[1]=true;
    inque[1]=true;
    int cnt=0;
    bool flag=true;
    while(!q.empty()){
        int sz=q.size();
        cnt++;
        vector<int> temp;
        for(int i=0;i<sz;i++){
            int node=q.front();
            q.pop();
            inque[node]=false;
            for(auto &child:adj[node]){
                if(!vis[child]){
                    vis[child]=true;
                    q.push(child);
                    inque[child]=true;
                    temp.push_back(child);
                }
            }
        }
        sort(begin(temp),end(temp));
        if(flag){
            vector<int> prev;
            for(int i=1;i<=n;i++){
                if(!vis[i]) prev.push_back(i);
            }
            sort(begin(prev),end(prev));
            if(prev==temp) flag=false;
        }
        else{
            vector<int> prev;
            for(int i=1;i<=n;i++){
                if(!vis[i] && !inque[i]) prev.push_back(i);
            }
            sort(begin(prev),end(prev));
            if(prev==temp){
                cout << cnt-1;
                return 0;
            }
        }
    }
    cout << "-1";
}
