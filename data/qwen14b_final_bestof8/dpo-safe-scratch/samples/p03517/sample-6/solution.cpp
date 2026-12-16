#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

bool compareEdges(Edge e1, Edge e2) {
    return e1.w < e2.w;
}

int find(vector<int> &parent, int i) {
    if (parent[i] == i)
        return i;
    return parent[i] = find(parent, parent[i]);
}

void unionSets(vector<int> &parent, vector<int> &rank, int x, int y) {
    int rootX = find(parent, x);
    int rootY = find(parent, y);

    if (rootX != rootY) {
        if (rank[rootX] > rank[rootY])
            parent[rootY] = rootX;
        else if (rank[rootX] < rank[rootY])
            parent[rootX] = rootY;
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> colors(N + 1);
    for (int i = 1; i <= N; ++i)
        cin >> colors[i];

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i)
        cin >> edges[i].u >> edges[i].v >> edges[i].w;

    sort(edges.begin(), edges.end(), compareEdges);

    vector<vector<pair<int, int>>> adj(K + 1);
    for (const auto &edge : edges) {
        int uColor = colors[edge.u];
        int vColor = colors[edge.v];
        if (uColor == 0 || vColor == 0) {
            adj[uColor ? uColor : vColor].emplace_back(vColor ? vColor : uColor, edge.w);
        }
    }

    for (int color = 1; color <= K; ++color) {
        if (adj[color].empty()) {
            cout << "-1\n";
            return 0;
        }
    }

    vector<int> parent(K + 1), rank(K + 1, 0);
    for (int i = 1; i <= K; ++i)
        parent[i] = i;

    long long mstWeight = 0;
    for (int color = 1; color <= K; ++color) {
        vector<Edge> colorEdges;
        for (const auto &p : adj[color]) {
            colorEdges.push_back({color, p.first, p.second});
        }

        sort(colorEdges.begin(), colorEdges.end(), compareEdges);

        for (const auto &e : colorEdges) {
            int u = find(parent, e.u);
            int v = find(parent, e.v);
            if (u != v) {
                unionSets(parent, rank, u, v);
                mstWeight += e.w;
            }
        }
    }

    vector<bool> visited(K + 1, false);
    for (int i = 1; i <= K; ++i)
        visited[find(parent, i)] = true;

    int components = 0;
    for (int i = 1; i <= K; ++i) {
        if (visited[i])
            components++;
    }

    if (components > 1) {
        cout << "-1\n";
    } else {
        cout << mstWeight << "\n";
    }

    return 0;
}
