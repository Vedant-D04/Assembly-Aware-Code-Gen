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

bool compareEdges(const Edge &a, const Edge &b) {
    return a.w < b.w;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> colors(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> colors[i];
    }

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    sort(edges.begin(), edges.end(), compareEdges);

    UnionFind uf(K);
    map<int, int> colorToIndex;

    ll mstWeight = 0;
    int edgesUsed = 0;

    for (const auto &edge : edges) {
        int uColor = colors[edge.u];
        int vColor = colors[edge.v];

        if (uColor == 0) {
            if (!colorToIndex.count(uColor)) {
                colorToIndex[uColor] = colorToIndex.size() + 1;
            }
            uColor = colorToIndex[uColor];
        }
        if (vColor == 0) {
            if (!colorToIndex.count(vColor)) {
                colorToIndex[vColor] = colorToIndex.size() + 1;
            }
            vColor = colorToIndex[vColor];
        }

        if (uf.find(uColor) != uf.find(vColor)) {
            uf.unite(uColor, vColor);
            mstWeight += edge.w;
            edgesUsed++;
        }
    }

    if (edgesUsed < K - 1) {
        cout << "-1\n";
    } else {
        cout << mstWeight << "\n";
    }

    return 0;
}
