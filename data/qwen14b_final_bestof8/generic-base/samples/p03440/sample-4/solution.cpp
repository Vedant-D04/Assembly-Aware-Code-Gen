#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct UnionFind {
    vector<int> parent;
    vector<int> rank;

    UnionFind(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }

    int find(int u) {
        if (parent[u] != u) parent[u] = find(parent[u]);
        return parent[u];
    }

    void unite(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) return;
        if (rank[u] < rank[v]) swap(u, v);
        parent[v] = u;
        if (rank[u] == rank[v]) rank[u]++;
    }
};

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> values(N);
    for (int &v : values) cin >> v;
    
    UnionFind uf(N);
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        uf.unite(x, y);
    }
    
    vector<int> component_values;
    for (int i = 0; i < N; ++i) {
        if (uf.find(i) == i) {
            component_values.push_back(values[i]);
        }
    }
    
    if (component_values.size() == 1) {
        cout << "0\n";
    } else if (component_values.size() > 1) {
        nth_element(component_values.begin(), component_values.begin() + 1, component_values.end());
        cout << component_values[0] + component_values[1] << "\n";
    } else {
        cout << "Impossible\n";
    }
    
    return 0;
}
