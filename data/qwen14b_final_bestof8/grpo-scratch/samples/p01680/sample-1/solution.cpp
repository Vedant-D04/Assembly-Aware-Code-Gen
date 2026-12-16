#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int find(vector<int>& parent, int i) {
    if (parent[i] == i) return i;
    return parent[i] = find(parent, parent[i]);
}

void union_sets(vector<int>& parent, vector<int>& rank, int a, int b) {
    int rootA = find(parent, a);
    int rootB = find(parent, b);
    if (rootA != rootB) {
        if (rank[rootA] > rank[rootB]) {
            parent[rootB] = rootA;
        } else if (rank[rootA] < rank[rootB]) {
            parent[rootA] = rootB;
        } else {
            parent[rootB] = rootA;
            rank[rootA]++;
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

        vector<int> parent(N + 1);
        vector<int> rank(N + 1, 0);
        for (int i = 1; i <= N; ++i) {
            parent[i] = i;
        }

        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            union_sets(parent, rank, a, b);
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

        cout << result << '\n';
    }

    return 0;
}
