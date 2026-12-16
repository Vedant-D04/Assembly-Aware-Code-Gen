#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int find(vector<int>& parent, int i) {
    if (parent[i] != i) {
        parent[i] = find(parent, parent[i]);
    }
    return parent[i];
}

void unite(vector<int>& parent, vector<int>& rank, int i, int j) {
    int rooti = find(parent, i);
    int rootj = find(parent, j);
    if (rooti != rootj) {
        if (rank[rooti] > rank[rootj]) {
            parent[rootj] = rooti;
        } else if (rank[rooti] < rank[rootj]) {
            parent[rooti] = rootj;
        } else {
            parent[rootj] = rooti;
            rank[rooti]++;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    while (true) {
        int N, M;
        cin >> N >> M;
        if (N == 0 && M == 0) break;

        vector<vector<int>> adj(N + 1);
        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        vector<int> parent(N + 1), rank(N + 1, 0);
        for (int i = 1; i <= N; ++i) {
            parent[i] = i;
        }

        for (int i = 1; i <= N; ++i) {
            for (int j : adj[i]) {
                unite(parent, rank, i, j);
            }
        }

        unordered_map<int, int> componentSize;
        for (int i = 1; i <= N; ++i) {
            componentSize[find(parent, i)]++;
        }

        long long result = 1;
        for (auto& [_, size] : componentSize) {
            result = (result * (1LL << size)) % MOD;
        }

        cout << result << "\n";
    }

    return 0;
}
