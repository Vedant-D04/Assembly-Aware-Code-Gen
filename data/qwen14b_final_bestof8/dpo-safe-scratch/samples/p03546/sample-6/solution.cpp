#include <bits/stdc++.h>
using namespace std;

int main(){
    int H,W;
    cin >> H >> W;
    vector<vector<int>> cost(10,vector<int>(10));
    for(int i = 0; i < 10; ++i){
        for(int j = 0; j < 10; ++j){
            cin >> cost[i][j];
        }
    }
    vector<vector<int>> A(H,vector<int>(W));
    for(int i = 0; i < H; ++i){
        for(int j = 0; j < W; ++j){
            cin >> A[i][j];
        }
    }
    
    // Dijkstra's algorithm to find the shortest path from each digit to 1
    const int INF = 1e9+7;
    for(int i = 0; i < 10; ++i){
        vector<int> dist(10,INF);
        dist[i] = 0;
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>> pq;
        pq.emplace(0,i);
        while(!pq.empty()){
            auto [d,v] = pq.top(); pq.pop();
            if(d != dist[v]) continue;
            for(int u = 0; u < 10; ++u){
                if(dist[u] > dist[v] + cost[v][u]){
                    dist[u] = dist[v] + cost[v][u];
                    pq.emplace(dist[u],u);
                }
            }
        }
        for(int d = 0; d < 10; ++d){
            cost[d][1] = min(cost[d][1],dist[1]);
        }
    }
    
    int ans = 0;
    for(int i = 0; i < H; ++i){
        for(int j = 0; j < W; ++j){
            if(A[i][j] != -1){
                ans += cost[A[i][j]][1];
            }
        }
    }
    cout << ans;
}
