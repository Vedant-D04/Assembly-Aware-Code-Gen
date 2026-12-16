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
    set<int> current = {1};
    set<int> visited = current;
    int cnt = 0;
    bool flag = false;
    while(true){
        set<int> found;
        for(auto &v : current){
            for(auto &u : adj[v]){
                if(visited.count(u)==0)
                    found.insert(u);
            }
        }
        if(found.size()==0){
            break;
        }
        if(current==found){
            flag = true;
            break;
        }
        current = found;
        visited.insert(found.begin(),found.end());
        cnt++;
    }
    if(flag){
        cout << -1;
    }
    else{
        cout << cnt;
    }
}
