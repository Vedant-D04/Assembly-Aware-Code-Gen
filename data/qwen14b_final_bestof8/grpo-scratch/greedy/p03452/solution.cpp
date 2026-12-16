#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> rank(N + 1, 0);
    vector<int> parent(N + 1, 0);

    for (int i = 1; i <= N; ++i) {
        parent[i] = i;
        rank[i] = 1;
    }

    auto find = [&](int u) -> int {
        if (u != parent[u]) {
            parent[u] = find(parent[u]);
        }
        return parent[u];
    };

    auto union_sets = [&](int u, int v, int diff) -> bool {
        int root_u = find(u);
        int root_v = find(v);

        if (root_u == root_v) {
            return true;
        }

        if (rank[root_u] > rank[root_v]) {
            parent[root_v] = root_u;
        } else if (rank[root_u] < rank[root_v]) {
            parent[root_u] = root_v;
        } else {
            parent[root_v] = root_u;
            rank[root_u]++;
        }

        return true;
    };

    unordered_map<int, int> diff_map;

    for (int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;

        if (diff_map.count(L) && diff_map.count(R)) {
            if (diff_map[R] - diff_map[L] != D) {
                cout << "No" << endl;
                return 0;
            }
        } else if (diff_map.count(L)) {
            diff_map[R] = diff_map[L] + D;
        } else if (diff_map.count(R)) {
            diff_map[L] = diff_map[R] - D;
        } else {
            diff_map[L] = 0;
            diff_map[R] = D;
        }

        if (!union_sets(L, R, D)) {
            cout << "No" << endl;
            return 0;
        }
    }

    cout << "Yes" << endl;
    return 0;
}
