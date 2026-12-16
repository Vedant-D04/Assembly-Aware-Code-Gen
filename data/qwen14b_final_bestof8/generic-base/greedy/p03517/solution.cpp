#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

int find(vector<int> &ds, int i) {
    return ds[i] < 0 ? i : ds[i] = find(ds, ds[i]);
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
    for (auto &c : colors) cin >> c;

    vector<Edge> edges(M);
    for (auto &e : edges) cin >> e.u >> e.v >> e.w;

    // Filter out edges where both vertices are already colored the same
    vector<Edge> filtered_edges;
    for (const auto &e : edges) {
        int cu = colors[e.u - 1], cv = colors[e.v - 1];
        if (cu && cv && cu == cv) continue;
        filtered_edges.push_back(e);
    }

    // Kruskal's algorithm to find MST of the filtered edges
    sort(filtered_edges.begin(), filtered_edges.end(), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });

    vector<int> ds(K + 1, -1);
    long long mst_weight = 0;
    int edges_used = 0;

    for (const auto &e : filtered_edges) {
        int cu = colors[e.u - 1], cv = colors[e.v - 1];
        int u = cu ? cu : find(ds, e.u);
        int v = cv ? cv : find(ds, e.v);

        if (u != v) {
            merge(ds, u, v);
            mst_weight += e.w;
            edges_used++;
        }
    }

    // Check if all colors are connected
    int components = 0;
    for (int i = 1; i <= K; ++i) {
        if (ds[i] < 0) components++;
    }

    if (components > 1) {
        cout << -1 << '\n';
    } else {
        cout << mst_weight << '\n';
    }

    return 0;
}
