#include <bits/stdc++.h>

using namespace std;

class DSU {
    vector<int> parent, size;
public:
    DSU(int n) : parent(n), size(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    
    int find(int x) {
        return parent[x] == x ? x : (parent[x] = find(parent[x]));
    }
    
    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return;
        if (size[x] < size[y]) swap(x, y);
        parent[y] = x;
        size[x] += size[y];
    }
};

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }
    
    DSU dsu(n);
    for (int i = 0; i < m; i++) {
        int x, y;
        scanf("%d %d", &x, &y);
        dsu.unite(x, y);
    }
    
    vector<vector<int>> components(n);
    for (int i = 0; i < n; i++) {
        components[dsu.find(i)].push_back(a[i]);
    }
    
    int component_count = 0;
    for (const auto& comp : components) {
        if (!comp.empty()) component_count++;
    }
    
    if (component_count <= 1) {
        printf("%d\n", component_count == 1 ? 0 : -1);
        return 0;
    }
    
    int edges_needed = component_count - 1;
    long long total_cost = 0;
    vector<int> remaining;
    
    for (auto& comp : components) {
        if (comp.empty()) continue;
        sort(comp.begin(), comp.end());
        total_cost += comp.front();
        if ((int)comp.size() > 1) {
            remaining.insert(remaining.end(), comp.begin() + 1, comp.end());
        }
    }
    
    sort(remaining.begin(), remaining.end());
    for (int i = 0; i < edges_needed; ++i) {
        total_cost += remaining[i];
    }
    
    cout << total_cost << '\n';
    return 0;
}
