#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

struct DSU {
    vector<int> parent, rank;
    DSU(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int u) {
        if (parent[u] != u) parent[u] = find(parent[u]);
        return parent[u];
    }
    bool merge(int u, int v) {
        int pu = find(u), pv = find(v);
        if (pu == pv) return false;
        if (rank[pu] > rank[pv]) parent[pv] = pu;
        else if (rank[pu] < rank[pv]) parent[pu] = pv;
        else {
            parent[pv] = pu;
            rank[pu]++;
        }
        return true;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M, K;
    cin >> N >> M >> K;
    vector<int> c(N);
    for(auto &x : c) cin >> x;
    
    vector<Edge> edges(M);
    for(int i=0;i<M;++i){
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].u--; edges[i].v--;
    }
    
    // Separate edges based on colors
    vector<vector<pair<int,int>>> color_edges(K+1);
    for(auto &e : edges){
        int cu = c[e.u], cv = c[e.v];
        if(cu != 0 && cv != 0){
            if(cu == cv) continue;
            color_edges[cu].emplace_back(cv, e.w);
            color_edges[cv].emplace_back(cu, e.w);
        }
    }
    
    // Kruskal's algorithm for each color
    vector<long long> mst_cost(K+1, LLONG_MAX);
    for(int i=1;i<=K;++i){
        DSU dsu(K+1);
        vector<Edge> color_e = {{-1,-1,0}};
        for(auto &[v,w] : color_edges[i]){
            color_e.emplace_back(i, v, w);
        }
        sort(color_e.begin(), color_e.end(), [](const auto &a, const auto &b){
            return a.w < b.w;
        });
        
        long long cost = 0;
        int used = 0;
        for(const auto &e : color_e){
            if(dsu.merge(e.u, e.v)){
                cost += e.w;
                used++;
                if(used == K) break;
            }
        }
        
        if(used == K){
            mst_cost[i] = cost;
        }else{
            mst_cost[i] = -1;
        }
    }
    
    // Find the minimum possible sum of MST costs
    long long ans = LLONG_MAX;
    for(int i=1;i<=K;++i){
        if(mst_cost[i] == -1) continue;
        ans = min(ans, mst_cost[i]);
    }
    
    if(ans == LLONG_MAX) ans = -1;
    cout << ans << "\n";
    
    return 0;
}
