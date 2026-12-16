#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, weight;
};

bool operator<(const Edge &a, const Edge &b) {
    return a.weight < b.weight;
}

int find(vector<int> &ds, int i) {
    return ds[i] < 0 ? i : (ds[i] = find(ds, ds[i]));
}

void merge(vector<int> &ds, int i, int j) {
    if ((i = find(ds, i)) == (j = find(ds, j))) return;
    if (ds[i] > ds[j]) swap(i, j);
    ds[i] += ds[j];
    ds[j] = i;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;
    vector<int> colors(N);
    for (int &c : colors) cin >> c;

    vector<Edge> edges(M);
    for (auto &e : edges) cin >> e.u >> e.v >> e.weight;

    // Kruskal's algorithm to find MST of G'
    vector<vector<Edge>> color_edges(K + 1);
    for (const auto &e : edges) {
        int u_color = colors[e.u - 1] ? colors[e.u - 1] : 0;
        int v_color = colors[e.v - 1] ? colors[e.v - 1] : 0;
        if (u_color && v_color && u_color != v_color) {
            color_edges[u_color].emplace_back(u_color, v_color, e.weight);
            color_edges[v_color].emplace_back(v_color, u_color, e.weight);
        }
    }

    long long total_cost = 0;
    for (int k = 1; k <= K; ++k) {
        if (color_edges[k].empty()) continue;
        sort(color_edges[k].begin(), color_edges[k].end());
        vector<int> ds(K + 1, -1);
        long long cost = 0;
        int components = K;
        for (const auto &e : color_edges[k]) {
            if (find(ds, e.u) != find(ds, e.v)) {
                merge(ds, e.u, e.v);
                cost += e.weight;
                if (--components == 1) break;
            }
        }
        if (components > 1) {
            cout << "-1\n";
            return 0;
        }
        total_cost += cost;
    }

    cout << total_cost << '\n';
    return 0;
}
