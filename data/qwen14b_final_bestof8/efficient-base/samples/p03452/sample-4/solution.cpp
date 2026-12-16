#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> rank(N + 1, 1);
    vector<int> parent(N + 1);
    iota(parent.begin(), parent.end(), 0);

    auto find = [&](int u) -> int {
        return parent[u] == u ? u : parent[u] = find(parent[u]);
    };

    auto unite = [&](int u, int v, int d) -> bool {
        int rootU = find(u);
        int rootV = find(v);

        if (rootU == rootV) {
            return false;
        }

        if (rank[rootU] > rank[rootV]) {
            swap(rootU, rootV);
            swap(u, v);
            d = -d;
        }

        parent[rootU] = rootV;
        rank[rootV] += rank[rootU];

        return true;
    };

    bool consistent = true;
    for (int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;

        if (!unite(L, R, D)) {
            consistent = false;
        }
    }

    cout << (consistent ? "Yes\n" : "No\n");

    return 0;
}
