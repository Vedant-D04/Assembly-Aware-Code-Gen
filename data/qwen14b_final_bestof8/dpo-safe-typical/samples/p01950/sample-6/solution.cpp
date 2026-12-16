#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200000;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> G(n * 2);
    
    for(int i = 0; i < m; ++i){
        int a, b;
        cin >> a >> b;
        --a; --b;
        G[a].push_back(b + n);
        G[b].push_back(a + n);
        G[a + n].push_back(b);
        G[b + n].push_back(a);
    }
    
    vector<int> dist(n * 2, -1);
    queue<int> que;
    dist[0] = 0;
    que.push(0);
    
    int ans = 0;
    int max_dist = 0;
    
    while(!que.empty()){
        int siz = que.size();
        for(int i = 0; i < siz; ++i){
            int v = que.front(); que.pop();
            for(int to : G[v]){
                if(dist[to] == -1){
                    dist[to] = dist[v] + 1;
                    que.push(to);
                    if(max_dist < dist[to]){
                        max_dist = dist[to];
                    }
                }
            }
        }
    }
    
    for(int i = 0; i < n; ++i){
        if(dist[i] == -1 || dist[i + n] == -1){
            cout << -1 << '\n';
            return 0;
        }
        ans = max(ans, max(dist[i], dist[i + n]) - 1);
    }
    
    cout << ans << '\n';
    
    return 0;
}
