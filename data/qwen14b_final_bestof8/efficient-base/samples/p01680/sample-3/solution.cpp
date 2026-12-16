#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int find(int x, vector<int>& parent) {
    if (parent[x] != x) parent[x] = find(parent[x], parent);
    return parent[x];
}

void unite(int x, int y, vector<int>& parent, vector<int>& rank) {
    x = find(x, parent);
    y = find(y, parent);
    if (x == y) return;
    if (rank[x] > rank[y]) {
        parent[y] = x;
    } else {
        parent[x] = y;
        if (rank[x] == rank[y]) rank[y]++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N, M;
        cin >> N >> M;
        if (N == 0 && M == 0) break;

        vector<vector<int>> adj(N + 1);
        vector<int> parent(N + 1);
        vector<int> rank(N + 1, 0);

        for (int i = 1; i <= N; ++i) parent[i] = i;

        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
            unite(a, b, parent, rank);
        }

        int components = 0;
        for (int i = 1; i <= N; ++i) {
            if (parent[i] == i) components++;
        }

        long long result = 1;
        for (int i = 0; i < components; ++i) {
            result = (result * 2) % MOD;
        }

        cout << result << '\n';
    }

    return 0;
}
