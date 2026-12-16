#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    vector<int> a(N);
    for(auto &x: a) cin >> x;
    
    vector<vector<int>> g(N);
    for(int i=0; i<M; ++i){
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    
    vector<bool> visited(N, false);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    
    auto dfs = [&](auto &&dfs, int u) -> void {
        if(visited[u]) return;
        visited[u] = true;
        pq.push({a[u], u});
        for(int v: g[u]){
            dfs(dfs, v);
        }
    };
    
    long long res = 0;
    int components = 0;
    
    for(int i=0; i<N; ++i){
        if(!visited[i]){
            components++;
            dfs(dfs, i);
            if(components > 1){
                res += pq.top().first;
                pq.pop();
            }
        }
    }
    
    if(components > 1) cout << "Impossible\n";
    else cout << res << "\n";
    
    return 0;
}
