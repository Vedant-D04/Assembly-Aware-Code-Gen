#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N,M;
    cin >> N >> M;
    vector<int> comp(N+1,0);
    vector<vector<pair<int,int>>> G(N+1);
    for(int i=0;i<M;i++){
        int L,R,D;
        cin >> L >> R >> D;
        G[L].push_back({R,D});
        G[R].push_back({L,-D});
    }
    queue<int> q;
    vector<bool> vis(N+1,false);
    for(int i=1;i<=N;i++){
        if(!vis[i]){
            q.push(i);
            vis[i] = true;
            while(!q.empty()){
                int v = q.front();
                q.pop();
                for(auto [u,d]:G[v]){
                    if(vis[u]){
                        if(comp[u]!=comp[v]+d){
                            cout << "No\n";
                            return 0;
                        }
                    }else{
                        vis[u] = true;
                        comp[u] = comp[v] + d;
                        q.push(u);
                    }
                }
            }
        }
    }
    cout << "Yes\n";
}
