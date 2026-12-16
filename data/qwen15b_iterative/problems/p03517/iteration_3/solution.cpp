#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

struct Edge {
    int u, v, w;
};

bool cmp(const Edge& e1, const Edge& e2) {
    return e1.w < e2.w;
}

int find(vector<int>& parent, int i) {
    if (parent[i] == i)
        return i;
    return find(parent, parent[i]);
}

void unionSet(vector<int>& parent, vector<int>& rank, int x, int y) {
    int px = find(parent, x);
    int py = find(parent, y);

    if (rank[px] > rank[py])
        parent[py] = px;
    else if (rank[px] < rank[py])
        parent[px] = py;
    else {
        parent[py] = px;
        rank[px]++;
    }
}

int main() {
    int N, M, K;
    cin >> N >> M >> K;

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    sort(edges.begin(), edges.end(), cmp);

    vector<int> parent(N + 1);
    vector<int> rank(N + 1);

    for (int i = 1; i <= N; ++i) {
        parent[i] = i;
        rank[i] = 0;
    }

    int totalWeight = 0;
    int numEdges = 0;

    for (const auto& edge : edges) {
        int x = find(parent, edge.u);
        int y = find(parent, edge.v);

        if (x != y) {
            unionSet(parent, rank, x, y);
            totalWeight += edge.w;
            numEdges++;

            if (numEdges == K - 1)
                break;
        }
    }

    if (numEdges < K - 1)
        cout << -1 << endl;
    else
        cout << totalWeight << endl;

    return 0;
}
