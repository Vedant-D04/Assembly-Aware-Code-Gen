#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> rank(N + 1, 0), parent(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        parent[i] = i;
    }

    auto find = [&](int x) {
        return parent[x] == x ? x : (parent[x] = find(parent[x]));
    };

    auto unite = [&](int x, int y) {
        x = find(x);
        y = find(y);
        if (x != y) {
            if (rank[x] > rank[y]) {
                parent[y] = x;
            } else {
                parent[x] = y;
                if (rank[x] == rank[y]) {
                    rank[y]++;
                }
            }
        }
    };

    for (int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;
        int rootL = find(L);
        int rootR = find(R);
        if (rootL == rootR) {
            if (D != 0) {
                cout << "No\n";
                return 0;
            }
        } else {
            unite(L, R);
            parent[rootR] = rootL + D;
        }
    }

    cout << "Yes\n";
    return 0;
}
