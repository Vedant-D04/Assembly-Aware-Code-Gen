#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
    bool operator<(const Edge& other) const { return w < other.w; }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M, K;
    cin >> N >> M >> K;
    
    vector<int> colors(N);
    for(auto &c : colors) cin >> c;
    
    vector<Edge> edges(M);
    for(auto &e : edges) cin >> e.u >> e.v >> e.w;
    
    // Union-Find structure
    vector<int> parent(K+1), size(K+1, 1);
    iota(parent.begin(), parent.end(), 0);
    
    auto find = [&](int x) {
        if(parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    };
    
    auto unite = [&](int x, int y) {
        x = find(x);
        y = find(y);
        if(x == y) return false;
        if(size[x] < size[y]) swap(x, y);
        parent[y] = x;
        size[x] += size[y];
        return true;
    };
    
    vector<vector<pair<int,int>>> adj(K+1);
    for(const auto &e : edges){
        int c1 = colors[e.u-1], c2 = colors[e.v-1];
        if(c1 == 0) adj[c2].emplace_back(e.u, e.w);
        else if(c2 == 0) adj[c1].emplace_back(e.v, e.w);
        else if(c1 != c2){
            adj[c1].emplace_back(c2, e.w);
            adj[c2].emplace_back(c1, e.w);
        }
    }
    
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    for(int i=1; i<=K; ++i){
        if(colors[i-1] == 0){
            if(adj[i].empty()) continue;
            for(const auto &[v, w] : adj[i]){
                pq.emplace(w, v);
            }
        }
    }
    
    long long mst_sum = 0;
    int edges_count = 0;
    while(!pq.empty()){
        auto [w, v] = pq.top(); pq.pop();
        int c = colors[v-1];
        if(c == 0) c = find(v);
        if(unite(c, i)){
            mst_sum += w;
            ++edges_count;
            if(edges_count == K-1) break;
        }
    }
    
    if(edges_count != K-1) cout << "-1\n";
    else cout << mst_sum << "\n";
}
