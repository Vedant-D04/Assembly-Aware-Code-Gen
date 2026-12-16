#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> parent(N + 1);
    vector<int> rank(N + 1, 0);
    vector<int> diff(N + 1, 0);

    for (int i = 1; i <= N; ++i) {
        parent[i] = i;
    }

    auto find = [&](int u) -> int {
        if (u != parent[u]) {
            int root = find(parent[u]);
            diff[u] += diff[parent[u]];
            parent[u] = root;
        }
        return parent[u];
    };

    auto unite = [&](int u, int v, int d) {
        int rootU = find(u);
        int rootV = find(v);
        if (rootU == rootV) {
            if (diff[u] - diff[v] != d) {
                cout << "No" << endl;
                return false;
            }
        } else {
            if (rank[rootU] > rank[rootV]) {
                parent[rootV] = rootU;
                diff[rootV] = diff[u] - diff[v] + d;
            } else {
                parent[rootU] = rootV;
                diff[rootU] = diff[v] - diff[u] - d;
                if (rank[rootU] == rank[rootV]) {
                    rank[rootV]++;
                }
            }
        }
        return true;
    };

    bool consistent = true;
    for (int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;
        if (!unite(L, R, D)) {
            consistent = false;
            break;
        }
    }

    if (consistent) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
