#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Edge {
    int u, v;
    ll w;
};

class UnionFind {
public:
    vector<int> parent;
    vector<int> rank;

    UnionFind(int n) {
        parent.resize(n + 1);
        rank.resize(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return;
        if (rank[x] < rank[y]) {
            parent[x] = y;
        } else {
            parent[y] = x;
            if (rank[x] == rank[y]) {
                rank[x]++;
            }
        }
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;
    vector<int> colors(N + 1);
    for (int i = 1; i <= N; ++i){
        cin >> colors[i];
    }

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i){
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    // Filter out edges where both vertices are already colored
    vector<Edge> filtered_edges;
    for (const auto& e : edges){
        if (colors[e.u] != 0 && colors[e.v] != 0){
            continue;
        }
        filtered_edges.push_back(e);
    }

    // Sort edges by weight
    sort(filtered_edges.begin(), filtered_edges.end(), [](const Edge& a, const Edge& b){
        return a.w < b.w;
    });

    UnionFind uf(K + N + 1);
    vector<ll> color_weights(K + 1, LLONG_MAX);

    ll total_weight = 0;
    for (const auto& e : filtered_edges){
        int u_color = colors[e.u] != 0 ? colors[e.u] : e.u + K;
        int v_color = colors[e.v] != 0 ? colors[e.v] : e.v + K;

        if (uf.find(u_color) != uf.find(v_color)){
            uf.unite(u_color, v_color);
            total_weight += e.w;
            color_weights[u_color] = min(color_weights[u_color], e.w);
            color_weights[v_color] = min(color_weights[v_color], e.w);
        }
    }

    // Check if all colors are connected
    int root = uf.find(1);
    bool all_connected = true;
    for (int i = 1; i <= K; ++i){
        if (uf.find(i) != root){
            all_connected = false;
            break;
        }
    }

    if (!all_connected){
        cout << "-1\n";
    } else {
        cout << total_weight << "\n";
    }

    return 0;
}
