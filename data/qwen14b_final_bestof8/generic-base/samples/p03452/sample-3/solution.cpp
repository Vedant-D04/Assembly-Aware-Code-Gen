#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> rank(N + 1, 0);
    vector<int> parent(N + 1, 0);
    iota(parent.begin(), parent.end(), 0);

    auto find = [&](int x) -> int {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    };

    auto union_sets = [&](int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx != ry) {
            if (rank[rx] > rank[ry]) {
                parent[ry] = rx;
            } else if (rank[rx] < rank[ry]) {
                parent[rx] = ry;
            } else {
                parent[ry] = rx;
                rank[rx]++;
            }
        }
    };

    for (int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;

        int rootL = find(L), rootR = find(R);
        if (rootL == rootR) {
            if (D != 0) {
                cout << "No";
                return 0;
            }
        } else {
            union_sets(L, R);
        }
    }

    cout << "Yes";
    return 0;
}
