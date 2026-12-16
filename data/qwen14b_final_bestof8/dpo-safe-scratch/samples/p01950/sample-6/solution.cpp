#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin>>n>>m;
    vector<vector<int>> g(n+1);
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> state(n+1,0);
    state[1]=1;
    queue<int> q;
    q.push(1);
    int res=0;
    vector<int> visited(n+1,0);
    visited[1]=1;
    bool flag=false;
    while(!q.empty()){
        int sz=q.size();
        res++;
        for(int i=0;i<sz;i++){
            int now=q.front();
            q.pop();
            for(auto next:g[now]){
                if(visited[next]){
                    flag=true;
                }
                else{
                    visited[next]=1;
                    q.push(next);
                }
            }
        }
        if(flag){
            cout<<-1;
            return 0;
        }
    }
    cout<<res;
}
