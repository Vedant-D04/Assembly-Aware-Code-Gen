#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

bool compareEdges(const Edge &a, const Edge &b) {
    return a.w < b.w;
}

int find(vector<int> &parent, int i) {
    if (parent[i] == i) return i;
    return parent[i] = find(parent, parent[i]);
}

void unionSet(vector<int> &parent, vector<int> &rank, int x, int y) {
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
        --edges[i].u;
        --edges[i].v;
    }

    sort(edges.begin(), edges.end(), compareEdges);

    vector<int> parent(K);
    vector<int> rank(K, 0);
    for (int i = 0; i < K; ++i) {
        parent[i] = i;
    }

    long long totalWeight = 0;
    int components = K;
    for (int i = 0; i < M; ++i) {
        int uColor = colors[edges[i].u] ? colors[edges[i].u] - 1 : -1;
        int vColor = colors[edges[i].v] ? colors[edges[i].v] - 1 : -1;

        if (uColor == -1 && vColor == -1) continue;

        if (uColor == -1) uColor = vColor;
        if (vColor == -1) vColor = uColor;

        if (find(parent, uColor) != find(parent, vColor)) {
            unionSet(parent, rank, uColor, vColor);
            totalWeight += edges[i].w;
            --components;
        }
    }

    if (components > 1) {
        cout << -1 << '\n';
    } else {
        cout << totalWeight << '\n';
    }

    return 0;
}
