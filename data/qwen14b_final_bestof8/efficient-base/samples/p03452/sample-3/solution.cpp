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
        while (x != parent[x]) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    };

    auto unite = [&](int x, int y, int d) -> bool {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX == rootY) {
            return true;
        }
        if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
        return false;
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
