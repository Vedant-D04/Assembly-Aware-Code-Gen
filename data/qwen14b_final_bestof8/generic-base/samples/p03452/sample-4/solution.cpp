#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> parent(N + 1);
    vector<int> rank(N + 1, 0);
    vector<int> diff(N + 1, 0);

    for (int i = 1; i <= N; ++i) {
        parent[i] = i;
    }

    auto find = [&](int u) -> int {
        if (parent[u] != u) {
            int root = find(parent[u]);
            diff[u] += diff[parent[u]];
            parent[u] = root;
        }
        return parent[u];
    };

    auto unite = [&](int u, int v, int w) -> bool {
        int root_u = find(u);
        int root_v = find(v);
        if (root_u == root_v) {
            return diff[v] - diff[u] == w;
        }
        if (rank[root_u] < rank[root_v]) {
            swap(root_u, root_v);
            swap(u, v);
            w = -w;
        }
        parent[root_v] = root_u;
        diff[root_v] = diff[u] + w - diff[v];
        if (rank[root_u] == rank[root_v]) {
            ++rank[root_u];
        }
        return true;
    };

    bool consistent = true;
    for (int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;
        if (!unite(L, R, D)) {
            consistent = false;
            break;
        }
    }

    cout << (consistent ? "Yes" : "No") << endl;
    return 0;
}
