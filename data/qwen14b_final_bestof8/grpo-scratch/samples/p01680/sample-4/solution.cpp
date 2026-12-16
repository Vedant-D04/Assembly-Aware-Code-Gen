#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int find(vector<int>& parent, int i) {
    if (parent[i] == i) return i;
    return parent[i] = find(parent, parent[i]);
}

void union_sets(vector<int>& parent, vector<int>& rank, int i, int j) {
    int root_i = find(parent, i);
    int root_j = find(parent, j);
    if (root_i != root_j) {
        if (rank[root_i] > rank[root_j]) {
            parent[root_j] = root_i;
        } else if (rank[root_i] < rank[root_j]) {
            parent[root_i] = root_j;
        } else {
            parent[root_j] = root_i;
            rank[root_i]++;
        }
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
                if (find(parent, i) != find(parent, j)) {
                    union_sets(parent, rank, i, j);
                }
            }
        }

        int distinct_components = 0;
        for (int i = 1; i <= N; ++i) {
            if (parent[i] == i) {
                distinct_components++;
            }
        }

        long long result = 1;
        for (int i = 0; i < distinct_components; ++i) {
            result = (result * 2) % MOD;
        }

        cout << result << "\n";
    }

    return 0;
}
