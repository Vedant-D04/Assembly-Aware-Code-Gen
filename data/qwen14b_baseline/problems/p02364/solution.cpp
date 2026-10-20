#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int src, dest, weight;
};

bool compareEdges(const Edge& a, const Edge& b) {
    return a.weight < b.weight;
}

int find(vector<int>& parent, int i) {
    if (parent[i] == -1)
        return i;
    return find(parent, parent[i]);
}

void unionSets(vector<int>& parent, int x, int y) {
    int rootX = find(parent, x);
    int rootY = find(parent, y);
    if (rootX != rootY)
        parent[rootX] = rootY;
}

int kruskalMST(vector<Edge>& edges, int V) {
    vector<int> parent(V, -1);
    sort(edges.begin(), edges.end(), compareEdges);

    int mstWeight = 0;
    int edgeCount = 0;

    for (const auto& edge : edges) {
        int rootX = find(parent, edge.src);
        int rootY = find(parent, edge.dest);

        if (rootX != rootY) {
            unionSets(parent, rootX, rootY);
            mstWeight += edge.weight;
            edgeCount++;
            if (edgeCount == V - 1)
                break;
        }
    }

    return mstWeight;
}

int main() {
    int V, E;
    cin >> V >> E;

    vector<Edge> edges(E);
    for (int i = 0; i < E; ++i) {
        cin >> edges[i].src >> edges[i].dest >> edges[i].weight;
    }

    int result = kruskalMST(edges, V);
    cout << result << endl;

    return 0;
}
