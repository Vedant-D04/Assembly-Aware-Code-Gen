#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

int find(vector<int>& parent, int i) {
    if (parent[i] == -1)
        return i;
    return parent[i] = find(parent, parent[i]);
}

void union_sets(vector<int>& parent, int a, int b) {
    int rootA = find(parent, a);
    int rootB = find(parent, b);
    if (rootA != rootB)
        parent[rootA] = rootB;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;
    vector<int> color(N);
    for (auto& c : color) cin >> c;

    vector<Edge> edges(M);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    // Step 1: Paint vertices with color 0
    for (int i = 0; i < N; ++i) {
        if (color[i] == 0) {
            color[i] = i + 1; // Assign any color from 1 to K
        }
    }

    // Step 2: Create edges for the new graph G'
    vector<Edge> G_prime;
    for (const auto& e : edges) {
        if (color[e.u - 1] && color[e.v - 1]) {
            G_prime.push_back({color[e.u - 1], color[e.v - 1], e.w});
        }
    }

    // Step 3: Check if G' is connected
    vector<int> parent(K + 1, -1);
    for (const auto& e : G_prime) {
        union_sets(parent, e.u, e.v);
    }

    int components = 0;
    for (int i = 1; i <= K; ++i) {
        if (parent[i] == -1) {
            components++;
        }
    }

    if (components > 1) {
        cout << -1 << '\n';
        return 0;
    }

    // Step 4: Find the MST of G'
    sort(G_prime.begin(), G_prime.end(), [](const Edge& a, const Edge& b) {
        return a.w < b.w;
    });

    long long mst_weight = 0;
    parent.assign(K + 1, -1);
    for (const auto& e : G_prime) {
        int u_root = find(parent, e.u);
        int v_root = find(parent, e.v);
        if (u_root != v_root) {
            union_sets(parent, u_root, v_root);
            mst_weight += e.w;
        }
    }

    cout << mst_weight << '\n';

    return 0;
}
