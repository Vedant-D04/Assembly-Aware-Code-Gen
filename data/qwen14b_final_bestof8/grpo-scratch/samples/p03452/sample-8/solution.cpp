#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    vector<int> rank(N + 1, 1);
    vector<int> parent(N + 1);
    for (int i = 1; i <= N; ++i) {
        parent[i] = i;
    }

    auto find = [&](int x) -> int {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    };

    auto union_sets = [&](int x, int y) -> void {
        int rootX = find(x), rootY = find(y);
        if (rootX == rootY) {
            return;
        }
        if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    };

    for (int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;
        int diff = find(R) - find(L);
        if (diff != D) {
            union_sets(R, L + D);
        }
    }

    for (int i = 1; i <= N; ++i) {
        find(i);
    }

    unordered_map<int, int> roots;
    for (int i = 1; i <= N; ++i) {
        if (roots.find(parent[i]) == roots.end()) {
            roots[parent[i]] = i;
        } else {
            if (i - roots[parent[i]] != 0) {
                cout << "No";
                return 0;
            }
        }
    }

    cout << "Yes";
    return 0;
}
