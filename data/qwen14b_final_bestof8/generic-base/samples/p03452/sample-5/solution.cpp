#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> parent(N + 1), rank(N + 1, 1), diff(N + 1);
    
    // Initialize parent array
    iota(parent.begin(), parent.end(), 0);
    
    auto find = [&](int u) {
        while (u != parent[u]) {
            u = parent[u];
        }
        return u;
    };
    
    auto union_set = [&](int u, int v, int d) {
        int root_u = find(u);
        int root_v = find(v);
        
        if (root_u == root_v) {
            if (diff[v] - diff[u] != d) {
                cout << "No\n";
                return false;
            }
        } else {
            if (rank[root_u] > rank[root_v]) {
                parent[root_v] = root_u;
                diff[root_v] = diff[u] + d - diff[v];
            } else {
                parent[root_u] = root_v;
                diff[root_u] = diff[v] - d - diff[u];
                if (rank[root_u] == rank[root_v]) rank[root_v]++;
            }
        }
        return true;
    };
    
    bool consistent = true;
    for (int i = 0; i < M && consistent; ++i) {
        int L, R, D;
        cin >> L >> R >> D;
        consistent = union_set(L, R, D);
    }
    
    if (consistent) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    
    return 0;
}
