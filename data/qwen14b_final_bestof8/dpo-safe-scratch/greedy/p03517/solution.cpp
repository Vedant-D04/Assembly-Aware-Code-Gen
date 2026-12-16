#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Edge {
    int u, v;
    ll w;
};

bool operator<(const Edge &a, const Edge &b) {
    return a.w < b.w;
}

int find(vector<int> &parent, int u) {
    if (parent[u] == u) return u;
    return parent[u] = find(parent, parent[u]);
}

void union_sets(vector<int> &parent, vector<int> &rank, int u, int v) {
    int root_u = find(parent, u);
    int root_v = find(parent, v);
    if (root_u != root_v) {
        if (rank[root_u] > rank[root_v]) {
            parent[root_v] = root_u;
        } else if (rank[root_u] < rank[root_v]) {
            parent[root_u] = root_v;
        } else {
            parent[root_v] = root_u;
            rank[root_u]++;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> colors(N);
    for (int i = 0; i < N; ++i) {
        cin >> colors[i];
    }

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].u--;
        edges[i].v--;
    }

    // Sort edges by weight
    sort(edges.begin(), edges.end());

    // Kruskal's algorithm to find MST
    vector<int> parent(K + 1);
    vector<int> rank(K + 1, 0);
    for (int i = 1; i <= K; ++i) {
        parent[i] = i;
    }

    ll mst_weight = 0;
    int edges_used = 0;

    for (const auto &edge : edges) {
        int u_color = colors[edge.u] ? colors[edge.u] : -1;
        int v_color = colors[edge.v] ? colors[edge.v] : -1;

        if (u_color == 0 && v_color == 0) {
            // Both vertices are unpainted, we can paint them with any color
            // Let's paint them with the same color for now
            u_color = v_color = K + 1;
        } else if (u_color == 0) {
            // Only u is unpainted, paint it with v's color
            u_color = v_color;
        } else if (v_color == 0) {
            // Only v is unpainted, paint it with u's color
            v_color = u_color;
        }

        if (u_color != v_color) {
            int root_u = find(parent, u_color);
            int root_v = find(parent, v_color);
            if (root_u != root_v) {
                union_sets(parent, rank, root_u, root_v);
                mst_weight += edge.w;
                edges_used++;
            }
        }
    }

    // Check if all colors are connected
    int root = find(parent, 1);
    bool all_connected = true;
    for (int i = 2; i <= K; ++i) {
        if (find(parent, i) != root) {
            all_connected = false;
            break;
        }
    }

    if (!all_connected || edges_used < K - 1) {
        cout << "-1\n";
    } else {
        cout << mst_weight << "\n";
    }

    return 0;
}
