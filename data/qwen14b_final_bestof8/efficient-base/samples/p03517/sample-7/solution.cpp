#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct DisjointSet {
    vector<int> parent, rank;
    DisjointSet(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int u) {
        if (u != parent[u]) parent[u] = find(parent[u]);
        return parent[u];
    }
    void unite(int u, int v) {
        int pu = find(u), pv = find(v);
        if (pu == pv) return;
        if (rank[pu] > rank[pv]) swap(pu, pv);
        parent[pu] = pv;
        if (rank[pu] == rank[pv]) ++rank[pv];
    }
};

struct Edge {
    int u, v, w;
    bool operator<(const Edge& other) const { return w < other.w; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> color(N);
    for (int& c : color) cin >> c;

    vector<Edge> edges(M);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    // Build the initial graph with painted vertices
    DisjointSet ds(K + 1);
    vector<vector<pair<int, int>>> adj(K + 1);
    for (int i = 0; i < N; ++i) {
        if (color[i] != 0) {
            ds.unite(color[i], color[i]);
        }
    }

    // Add edges to the graph
    for (auto& e : edges) {
        int u = color[e.u - 1], v = color[e.v - 1];
        if (u != 0 && v != 0) {
            ds.unite(u, v);
            adj[u].emplace_back(v, e.w);
            adj[v].emplace_back(u, e.w);
        }
    }

    // Check if all colors are connected
    int root = ds.find(1);
    for (int i = 2; i <= K; ++i) {
        if (ds.find(i) != root) {
            cout << "-1\n";
            return 0;
        }
    }

    // Kruskal's algorithm to find MST in G'
    priority_queue<Edge, vector<Edge>, greater<>> pq;
    vector<bool> in_mst(K + 1, false);
    int mst_weight = 0;
    int edges_in_mst = 0;

    // Start from any color, say color 1
    in_mst[1] = true;
    for (auto& [v, w] : adj[1]) {
        pq.emplace(1, v, w);
    }

    while (!pq.empty() && edges_in_mst < K - 1) {
        Edge e = pq.top();
        pq.pop();
        if (in_mst[e.v]) continue;
        in_mst[e.v] = true;
        mst_weight += e.w;
        ++edges_in_mst;
        for (auto& [next_v, next_w] : adj[e.v]) {
            if (!in_mst[next_v]) {
                pq.emplace(e.v, next_v, next_w);
            }
        }
    }

    if (edges_in_mst < K - 1) {
        cout << "-1\n";
    } else {
        cout << mst_weight << "\n";
    }

    return 0;
}
