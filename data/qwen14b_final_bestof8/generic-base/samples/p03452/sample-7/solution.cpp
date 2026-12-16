#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    vector<int> parent(N + 1), rank(N + 1, 1);
    iota(parent.begin(), parent.end(), 0);

    auto find = [&](int u) -> int {
        return parent[u] == u ? u : parent[u] = find(parent[u]);
    };

    auto merge = [&](int u, int v, int diff) -> bool {
        int pu = find(u), pv = find(v);
        if (pu == pv) return false;
        if (rank[pu] > rank[pv]) {
            parent[pv] = pu;
        } else if (rank[pu] < rank[pv]) {
            parent[pu] = pv;
        } else {
            parent[pv] = pu;
            rank[pu]++;
        }
        return true;
    };

    for (int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;
        if (!merge(L, R, D)) {
            cout << "No";
            return 0;
        }
    }

    cout << "Yes";
    return 0;
}
