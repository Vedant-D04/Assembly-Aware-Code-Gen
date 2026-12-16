#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct UnionFind {
    vector<int> parent, rank;
    UnionFind(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }
    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return;
        if (rank[x] < rank[y]) swap(x, y);
        parent[y] = x;
        if (rank[x] == rank[y]) rank[x]++;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M, K;
    cin >> N >> M >> K;
    vector<int> c(N);
    for(auto &v:c) cin >> v;
    vector<tuple<int,int,int>> edges;
    for(int i=0;i<M;++i){
        int a, b, w;
        cin >> a >> b >> w;
        a--; b--;
        edges.emplace_back(w,a,b);
    }
    sort(edges.begin(),edges.end());
    
    // Create initial graph for each color
    vector<vector<pair<int,int>>> adj(K+1); // color -> list of (vertex, weight)
    for(const auto &[w,a,b]:edges){
        if(c[a]>0 && c[b]>0){
            if(c[a]==c[b]) continue;
            adj[c[a]].emplace_back(b,c[b]);
            adj[c[b]].emplace_back(a,c[a]);
        } else if(c[a]>0){
            adj[c[a]].emplace_back(b,c[b]);
        } else if(c[b]>0){
            adj[c[b]].emplace_back(a,c[a]);
        }
    }
    
    // Check connectivity
    UnionFind uf(N);
    for(const auto &[w,a,b]:edges){
        uf.unite(a,b);
    }
    int components = 0;
    for(int i=0;i<N;++i){
        if(uf.find(i)==i) components++;
    }
    if(components!=1){
        cout << "-1\n";
        return 0;
    }
    
    // Kruskal's algorithm to find MST
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
    for(const auto &[w,a,b]:edges){
        if(c[a]==0 || c[b]==0){
            pq.emplace(w,0);
        } else {
            if(c[a]!=c[b]){
                pq.emplace(w,c[a]);
                pq.emplace(w,c[b]);
            }
        }
    }
    ll mst_cost = 0;
    int used_edges = 0;
    while(!pq.empty()){
        auto [w,color] = pq.top();
        pq.pop();
        if(color==0){
            if(c[w]==0){
                mst_cost += w;
                used_edges++;
                c[w] = K+1;
            }
        } else {
            mst_cost += w;
            used_edges++;
        }
        if(used_edges==K-1) break;
    }
    
    if(used_edges!=K-1){
        cout << "-1\n";
    } else {
        cout << mst_cost << "\n";
    }
    
    return 0;
}
