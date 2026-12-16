#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N,Q;
    cin >> N >> Q;
    
    vector<int> g[N+1];
    for(int i=1;i<N;i++){
        int a,b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    
    vector<pair<int,int>> ops(Q);
    for(auto &op:ops){
        cin >> op.first >> op.second;
    }
    
    vector<int> inc(N+1,0);
    vector<int> dec(N+1,0);
    
    function<void(int,int,int)> dfs = [&](int u, int p, int d){
        inc[u] += d;
        for(auto v:g[u]){
            if(v!=p){
                dfs(v,u,d);
            }
        }
        dec[u] -= d;
    };
    
    for(auto &[u,x]:ops){
        dfs(u,-1,x);
    }
    
    vector<int> res(N+1,0);
    function<void(int,int)> dfs2 = [&](int u, int p){
        res[u] += inc[u];
        for(auto v:g[u]){
            if(v!=p){
                dfs2(v,u);
                res[u] += res[v];
            }
        }
        res[u] += dec[u];
    };
    
    dfs2(1,-1);
    
    for(int i=1;i<=N;i++){
        cout << res[i] << (i==N?"\n":" ");
    }
    
    return 0;
}
