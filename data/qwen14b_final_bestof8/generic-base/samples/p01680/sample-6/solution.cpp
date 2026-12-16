#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int find(vector<int>& parent, int i) {
    if (parent[i] == -1) return i;
    return parent[i] = find(parent, parent[i]);
}

void unite(vector<int>& parent, vector<int>& rank, int x, int y) {
    int rootX = find(parent, x);
    int rootY = find(parent, y);
    if (rootX != rootY) {
        if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            parent[rootX] = rootY;
            if (rank[rootX] == rank[rootY]) {
                rank[rootY]++;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    while (cin >> N >> M && N != 0) {
        vector<vector<int>> graph(N + 1);
        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            graph[a].push_back(b);
            graph[b].push_back(a);
        }

        vector<int> parent(N + 1, -1);
        vector<int> rank(N + 1, 0);
        for (int i = 1; i <= N; ++i) {
            for (int neighbor : graph[i]) {
                if (find(parent, i) != find(parent, neighbor)) {
                    unite(parent, rank, i, neighbor);
                }
            }
        }

        int components = 0;
        for (int i = 1; i <= N; ++i) {
            if (parent[i] == -1) components++;
        }

        long long result = 1;
        for (int i = 0; i < components; ++i) {
            result = (result * 2) % MOD;
        }
        cout << result << "\n";
    }

    return 0;
}
