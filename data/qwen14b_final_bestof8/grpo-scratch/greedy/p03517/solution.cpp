#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

bool compareEdges(const Edge &a, const Edge &b) {
    return a.w < b.w;
}

int find(vector<int> &parent, int i) {
    if (parent[i] == -1) return i;
    return parent[i] = find(parent, parent[i]);
}

void unionSet(vector<int> &parent, int x, int y) {
    int xset = find(parent, x);
    int yset = find(parent, y);
    if (xset != yset) {
        parent[xset] = yset;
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
        --edges[i].u;
        --edges[i].v;
    }

    sort(edges.begin(), edges.end(), compareEdges);

    vector<vector<pair<int, int>>> colorGraph(K);
    for (const auto &edge : edges) {
        int uColor = colors[edge.u];
        int vColor = colors[edge.v];
        if (uColor == 0) uColor = edge.u + 1;
        if (vColor == 0) vColor = edge.v + 1;
        if (uColor != vColor) {
            colorGraph[uColor - 1].emplace_back(vColor - 1, edge.w);
            colorGraph[vColor - 1].emplace_back(uColor - 1, edge.w);
        }
    }

    vector<int> parent(K, -1);
    long long mstWeight = 0;
    int edgesUsed = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, 0});

    while (!pq.empty()) {
        int weight = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if (parent[node] != -1) continue;

        parent[node] = node;
        mstWeight += weight;
        ++edgesUsed;

        for (const auto &neighbor : colorGraph[node]) {
            int neighborNode = neighbor.first;
            int neighborWeight = neighbor.second;
            if (parent[neighborNode] == -1) {
                pq.push({neighborWeight, neighborNode});
            }
        }
    }

    if (edgesUsed < K - 1) {
        cout << -1 << '\n';
    } else {
        cout << mstWeight << '\n';
    }

    return 0;
}
