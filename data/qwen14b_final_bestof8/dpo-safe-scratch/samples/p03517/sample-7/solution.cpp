#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Edge {
    int u, v;
    ll w;
};

bool cmp(Edge &a, Edge &b) {
    return a.w < b.w;
}

int find(vector<int> &parent, int u) {
    if (parent[u] == u) return u;
    return parent[u] = find(parent, parent[u]);
}

void merge(vector<int> &parent, vector<int> &rank, int u, int v) {
    int pu = find(parent, u);
    int pv = find(parent, v);
    if (pu == pv) return;
    if (rank[pu] > rank[pv]) {
        parent[pv] = pu;
    } else if (rank[pu] < rank[pv]) {
        parent[pu] = pv;
    } else {
        parent[pv] = pu;
        rank[pu]++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m, k;
    cin >> n >> m >> k;

    vector<int> colors(n);
    for (int &c : colors) cin >> c;

    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].u--;
        edges[i].v--;
    }

    // Step 1: Construct a graph where vertices are colors and edges are minimum weight edges between colors
    vector<vector<pair<int, ll>>> adj(k, vector<pair<int, ll>>());
    for (const auto &e : edges) {
        int c1 = colors[e.u];
        int c2 = colors[e.v];
        if (c1 == 0 || c2 == 0) continue;
        if (c1 == c2) continue;
        c1--; c2--;
        if (adj[c1].empty() || adj[c1].back().second > e.w) {
            adj[c1].emplace_back(c2, e.w);
        }
        if (adj[c2].empty() || adj[c2].back().second > e.w) {
            adj[c2].emplace_back(c1, e.w);
        }
    }

    // Step 2: Kruskal's algorithm to find MST of the color graph
    vector<Edge> color_edges;
    for (int i = 0; i < k; ++i) {
        for (const auto &p : adj[i]) {
            color_edges.emplace_back(i, p.first, p.second);
        }
    }
    sort(color_edges.begin(), color_edges.end(), cmp);

    vector<int> parent(k), rank(k, 0);
    for (int i = 0; i < k; ++i) parent[i] = i;

    ll mst_weight = 0;
    int components = k;
    for (const auto &e : color_edges) {
        int pu = find(parent, e.u);
        int pv = find(parent, e.v);
        if (pu == pv) continue;
        merge(parent, rank, pu, pv);
        mst_weight += e.w;
        components--;
        if (components == 1) break;
    }

    // Check if we have exactly one connected component
    if (components != 1) {
        cout << "-1\n";
    } else {
        cout << mst_weight << "\n";
    }

    return 0;
}
