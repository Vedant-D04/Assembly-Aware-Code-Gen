#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, weight;
};

bool compareEdges(const Edge &a, const Edge &b) {
    return a.weight < b.weight;
}

int find(int parent[], int i) {
    if (parent[i] == -1)
        return i;
    return parent[i] = find(parent, parent[i]);
}

void unionSet(int parent[], int rank[], int x, int y) {
    int xroot = find(parent, x);
    int yroot = find(parent, y);

    if (rank[xroot] < rank[yroot])
        parent[xroot] = yroot;
    else if (rank[xroot] > rank[yroot])
        parent[yroot] = xroot;
    else {
        parent[yroot] = xroot;
        rank[xroot]++;
    }
}

long long kruskal(vector<Edge> &edges, int V) {
    long long mst_weight = 0;
    int *parent = new int[V];
    int *rank = new int[V];

    for (int v = 0; v < V; ++v) {
        parent[v] = -1;
        rank[v] = 0;
    }

    sort(edges.begin(), edges.end(), compareEdges);

    int e = 0;
    int i = 0;

    while (e < V - 1 && i < edges.size()) {
        Edge next_edge = edges[i++];
        int x = find(parent, next_edge.u);
        int y = find(parent, next_edge.v);

        if (x != y) {
            unionSet(parent, rank, x, y);
            mst_weight += next_edge.weight;
            e++;
        }
    }

    delete[] parent;
    delete[] rank;

    return (e == V - 1) ? mst_weight : -1;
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

    vector<Edge> edges;
    for (int i = 0; i < M; ++i) {
        int a, b, w;
        cin >> a >> b >> w;
        --a;
        --b;
        edges.push_back({colors[a] ? colors[a] - 1 : a, colors[b] ? colors[b] - 1 : b, w});
    }

    long long result = kruskal(edges, K);
    cout << result;

    return 0;
}
