#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const int MOD = 1000000007;

int find(vector<int>& parent, int i) {
    if (parent[i] == i) return i;
    return parent[i] = find(parent, parent[i]);
}

void unite(vector<int>& parent, vector<int>& rank, int x, int y) {
    int rootX = find(parent, x);
    int rootY = find(parent, y);
    if (rootX != rootY) {
        if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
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

        vector<int> parent(N + 1);
        vector<int> rank(N + 1, 0);
        for (int i = 1; i <= N; ++i) {
            parent[i] = i;
        }

        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            unite(parent, rank, a, b);
        }

        int uniqueGroups = 0;
        for (int i = 1; i <= N; ++i) {
            if (parent[i] == i) {
                uniqueGroups++;
            }
        }

        long long result = 1;
        for (int i = 0; i < uniqueGroups; ++i) {
            result = (result * 2) % MOD;
        }

        cout << result << "\n";
    }

    return 0;
}
