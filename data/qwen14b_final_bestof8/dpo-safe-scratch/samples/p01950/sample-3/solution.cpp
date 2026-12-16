#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 100005;

vector<int> adj[MAXN];
int visited[MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n,m;
    cin >> n >> m;
    for(int i=0;i<m;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    queue<int> q;
    q.push(1);
    visited[1] = 1;
    int cnt = 0;
    set<int> current;
    current.insert(1);
    
    while(!q.empty()){
        int size = q.size();
        set<int> found;
        bool flag = true;
        
        for(int i=0;i<size;i++){
            int u = q.front();
            q.pop();
            
            for(auto &v : adj[u]){
                if(!visited[v]){
                    visited[v] = 1;
                    q.push(v);
                    found.insert(v);
                }
                else{
                    if(current.find(v) != current.end()){
                        flag = false;
                    }
                }
            }
        }
        
        if(flag){
            cnt++;
            current = found;
            if((int)current.size() == n){
                cout << cnt;
                return 0;
            }
        }
        else{
            cout << -1;
            return 0;
        }
    }
    
    return 0;
}
