#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int find(int x, vector<int>& parent) {
    return parent[x] == x ? x : parent[x] = find(parent[x], parent);
}

void unite(int x, int y, vector<int>& parent, vector<int>& rank) {
    x = find(x, parent);
    y = find(y, parent);
    if (x != y) {
        if (rank[x] < rank[y]) swap(x, y);
        parent[y] = x;
        if (rank[x] == rank[y]) rank[x]++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N, M;
        cin >> N >> M;
        if (N == 0 && M == 0) break;

        vector<int> parent(N + 1);
        vector<int> rank(N + 1, 1);
        for (int i = 1; i <= N; ++i) parent[i] = i;

        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            unite(a, b, parent, rank);
        }

        unordered_set<int> unique_parents;
        for (int i = 1; i <= N; ++i) {
            unique_parents.insert(find(i, parent));
        }

        int result = 1;
        for (int i = 0; i < unique_parents.size(); ++i) {
            result = (result * 2) % MOD;
        }

        cout << result << '\n';
    }

    return 0;
}
