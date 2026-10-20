#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Edge {
    int u, v, weight;
};

bool compareEdges(const Edge &a, const Edge &b) {
    return a.weight < b.weight;
}

int find(vector<int> &parent, int i) {
    if (parent[i] == -1)
        return i;
    return parent[i] = find(parent, parent[i]);
}

void unionSet(vector<int> &parent, int x, int y) {
    int rootX = find(parent, x);
    int rootY = find(parent, y);
    if (rootX != rootY)
        parent[rootX] = rootY;
}

int minSlimeSpan(int n, vector<Edge> &edges) {
    if (edges.size() < n - 1)
        return -1;

    sort(edges.begin(), edges.end(), compareEdges);

    vector<int> parent(n, -1);
    vector<Edge> result;
    int maxWeight = INT_MIN, minWeight = INT_MAX;

    for (const auto &edge : edges) {
        int u = edge.u - 1;
        int v = edge.v - 1;
        int weight = edge.weight;

        int rootU = find(parent, u);
        int rootV = find(parent, v);

        if (rootU != rootV) {
            unionSet(parent, rootU, rootV);
            result.push_back(edge);
            maxWeight = max(maxWeight, weight);
            minWeight = min(minWeight, weight);

            if (result.size() == n - 1)
                break;
        }
    }

    if (result.size() < n - 1)
        return -1;

    return maxWeight - minWeight;
}

int main() {
    int n, m;
    while (cin >> n >> m && n != 0 && m != 0) {
        vector<Edge> edges(m);
        for (int i = 0; i < m; ++i) {
            cin >> edges[i].u >> edges[i].v >> edges[i].weight;
        }
        cout << minSlimeSpan(n, edges) << endl;
    }
    return 0;
}
