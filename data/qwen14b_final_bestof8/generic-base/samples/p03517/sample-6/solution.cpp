#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

int find(vector<int> &ds, int i) {
    return ds[i] < 0 ? i : ds[i] = find(ds, ds[i]);
}

bool unite(vector<int> &ds, vector<vector<int>> &colors, int u, int v, int w) {
    int pu = find(ds, u), pv = find(ds, v);
    if (pu == pv) return false;
    if (ds[pu] > ds[pv]) swap(pu, pv);
    ds[pu] += ds[pv];
    ds[pv] = pu;
    colors[u].push_back({v, w});
    colors[v].push_back({u, w});
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;
    vector<int> c(N);
    for (int &x : c) cin >> x;
    vector<Edge> edges(M);
    for (auto &[u, v, w] : edges) {
        cin >> u >> v >> w;
        --u; --v;
    }

    vector<vector<int>> colors(K);
    vector<int> ds(K, -1);
    for (int i = 0; i < N; ++i) {
        if (c[i] != 0) {
            if (unite(ds, colors, c[i] - 1, c[i] - 1, 0)) return cout << -1, 0;
        }
    }

    sort(begin(edges), end(edges), [](const auto &a, const auto &b) { return a.w < b.w; });

    long long total = 0;
    for (const auto &[u, v, w] : edges) {
        if (c[u] == 0 && c[v] == 0) {
            for (int k = 0; k < K; ++k) {
                if (unite(ds, colors, k, k, 0)) return cout << -1, 0;
            }
        } else if (c[u] == 0) {
            if (unite(ds, colors, find(ds, c[v] - 1), u, w)) total += w;
        } else if (c[v] == 0) {
            if (unite(ds, colors, find(ds, c[u] - 1), v, w)) total += w;
        } else {
            int pu = find(ds, c[u] - 1), pv = find(ds, c[v] - 1);
            if (pu != pv) {
                total += w;
                if (ds[pu] > ds[pv]) swap(pu, pv);
                ds[pu] += ds[pv];
                ds[pv] = pu;
            }
        }
    }

    if (abs(*min_element(begin(ds), end(ds))) != K) return cout << -1, 0;

    cout << total;
}
