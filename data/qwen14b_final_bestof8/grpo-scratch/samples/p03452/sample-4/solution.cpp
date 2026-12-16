#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> rank(N + 1, 1);
    vector<int> parent(N + 1);
    for (int i = 1; i <= N; ++i) {
        parent[i] = i;
    }
    
    unordered_map<int, vector<pair<int, int>>> edges;
    
    for (int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;
        edges[L].emplace_back(R, D);
        edges[R].emplace_back(L, -D);
    }
    
    auto find = [&](int u) -> int {
        if (parent[u] != u) {
            parent[u] = find(parent[u]);
        }
        return parent[u];
    };
    
    auto merge = [&](int u, int v, int diff) -> bool {
        int pu = find(u), pv = find(v);
        if (pu == pv) {
            return true;
        }
        
        if (rank[pu] < rank[pv]) {
            swap(pu, pv);
            swap(u, v);
            diff = -diff;
        }
        
        parent[pv] = pu;
        if (rank[pu] == rank[pv]) {
            ++rank[pu];
        }
        return false;
    };
    
    for (int u = 1; u <= N; ++u) {
        int base = 0;
        for (auto [v, d] : edges[u]) {
            int pd = find(v);
            if (!base) {
                base = pd;
            } else if (find(pd) != base) {
                cout << "No\n";
                return 0;
            }
        }
        for (auto [v, d] : edges[u]) {
            if (!merge(u, v, d)) {
                cout << "No\n";
                return 0;
            }
        }
    }
    
    cout << "Yes\n";
    return 0;
}
