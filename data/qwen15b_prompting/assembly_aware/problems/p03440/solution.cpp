#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int u, v;
    long long weight;
};

bool cmp(const Edge& e1, const Edge& e2) {
    return e1.weight < e2.weight;
}

long long find(vector<int>& parent, int x) {
    if (parent[x] != x) {
        parent[x] = find(parent, parent[x]);
    }
    return parent[x];
}

void unionSet(vector<int>& parent, int x, int y) {
    int rootX = find(parent, x);
    int rootY = find(parent, y);
    if (rootX != rootY) {
        parent[rootX] = rootY;
    }
}

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;
    }
    
    sort(edges.begin(), edges.end(), cmp);
    
    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);
    
    long long totalCost = 0;
    bool isConnected = true;
    
    for (const auto& edge : edges) {
        if (find(parent, edge.u) == find(parent, edge.v)) {
            isConnected = false;
            break;
        }
        unionSet(parent, edge.u, edge.v);
        totalCost += edge.weight;
    }
    
    if (!isConnected) {
        cout << "Impossible" << endl;
    } else {
        cout << totalCost << endl;
    }
    
    return 0;
}
