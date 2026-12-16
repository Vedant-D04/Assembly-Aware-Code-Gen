#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> adj[n+1];
    for(int i=0;i<n-1;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    queue<int> q;
    q.push(1);
    vector<bool> visited(n+1,false);
    visited[1] = true;
    int count = 0;
    while(!q.empty()){
        int node = q.front();
        q.pop();
        count++;
        for(auto child:adj[node]){
            if(!visited[child]){
                visited[child] = true;
                q.push(child);
            }
        }
    }
    if(count%2==0){
        cout << "Bob";
    }
    else{
        cout << "Alice";
    }
}
