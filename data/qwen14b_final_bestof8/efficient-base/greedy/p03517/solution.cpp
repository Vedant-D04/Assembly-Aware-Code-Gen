#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Edge {
    int u, v;
    ll w;
};

bool operator<(const Edge& a, const Edge& b) {
    return a.w < b.w;
}

int find(vector<int>& parent, int i) {
    if (parent[i] == i) return i;
    return parent[i] = find(parent, parent[i]);
}

void unionSet(vector<int>& parent, vector<int>& rank, int x, int y) {
    int rootX = find(parent, x);
    int rootY = find(parent, y);
    if (rootX != rootY) {
        if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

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

    ll mstWeight = 0;
    int edgesUsed = 0;

    for (const auto& edge : edges) {
        int uColor = colors[edge.u] ? colors[edge.u] : -1;
        int vColor = colors[edge.v] ? colors[edge.v] : -1;

        if (uColor == 0 && vColor == 0) {
            continue;
        } else if (uColor == 0) {
            uColor = vColor;
        } else if (vColor == 0) {
            vColor = uColor;
        }

        if (uColor != vColor) {
            int rootU = find(parent, uColor);
            int rootV = find(parent, vColor);
            if (rootU != rootV) {
                unionSet(parent, rank, rootU, rootV);
                mstWeight += edge.w;
                edgesUsed++;
            }
        }
    }

    // Check if all colors are connected
    int uniqueColors = 0;
    for (int i = 1; i <= K; ++i) {
        if (find(parent, i) == i) {
            uniqueColors++;
        }
    }

    if (uniqueColors == 1) {
        cout << mstWeight << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}
