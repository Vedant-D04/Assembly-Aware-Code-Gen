#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct UnionFind {
    vector<int> parent, rank;
    UnionFind(int n) : parent(n), rank(n, 0) {
        for(int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int u) {
        if(u == parent[u]) return u;
        return parent[u] = find(parent[u]);
    }
    bool unite(int u, int v) {
        u = find(u), v = find(v);
        if(u == v) return false;
        if(rank[u] > rank[v]) swap(u, v);
        parent[u] = v;
        if(rank[u] == rank[v]) ++rank[v];
        return true;
    }
};

struct Edge {
    int u, v, w;
    Edge(int u, int v, int w) : u(u), v(v), w(w) {}
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    cin >> N >> M >> K;
    vector<int> c(N);
    for(int &x : c) cin >> x;
    vector<Edge> edges(M);
    for(int i = 0; i < M; ++i){
        int u, v, w;
        cin >> u >> v >> w;
        --u, --v;
        edges[i] = Edge(u, v, w);
    }
    sort(edges.begin(), edges.end());
    vector<vector<pair<int, int>>> adj(K);
    for(const auto& e : edges){
        int u = c[e.u], v = c[e.v];
        if(u && v && u != v){
            adj[u-1].emplace_back(v-1, e.w);
            adj[v-1].emplace_back(u-1, e.w);
        }
    }
    UnionFind uf(K);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    vector<bool> in_mst(K, false);
    ll mst_weight = 0;
    int edges_in_mst = 0;
    for(int i = 0; i < K; ++i){
        if(adj[i].empty()) continue;
        pq.emplace(adj[i][0].second, i);
        in_mst[i] = true;
    }
    while(!pq.empty()){
        int w, u;
        tie(w, u) = pq.top();
        pq.pop();
        if(in_mst[u]) continue;
        in_mst[u] = true;
        mst_weight += w;
        ++edges_in_mst;
        if(edges_in_mst == K-1) break;
        for(auto [v, weight] : adj[u]){
            if(in_mst[v]) continue;
            pq.emplace(weight, v);
        }
    }
    if(edges_in_mst < K-1){
        cout << -1 << '\n';
    } else {
        cout << mst_weight << '\n';
    }
    return 0;
}
