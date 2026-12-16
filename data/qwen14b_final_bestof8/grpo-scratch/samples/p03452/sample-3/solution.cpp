#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    vector<int> rank(N + 1, 0);
    vector<int> parent(N + 1, 0);
    vector<int> diff(N + 1, 0);

    for(int i = 1; i <= N; ++i) {
        parent[i] = i;
        rank[i] = 1;
    }

    auto find = [&](int u) -> int {
        if(u != parent[u]) {
            int root = find(parent[u]);
            diff[u] += diff[parent[u]];
            parent[u] = root;
        }
        return parent[u];
    };

    auto unite = [&](int u, int v, int w) {
        int rootu = find(u), rootv = find(v);
        if(rootu == rootv) {
            if(diff[u] - diff[v] != w) {
                cout << "No\n";
                exit(0);
            }
        } else {
            if(rank[rootu] > rank[rootv]) {
                parent[rootv] = rootu;
                diff[rootv] = diff[u] - diff[v] + w;
            } else {
                parent[rootu] = rootv;
                diff[rootu] = diff[v] - diff[u] - w;
                if(rank[rootu] == rank[rootv]) {
                    ++rank[rootv];
                }
            }
        }
    };

    for(int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;
        unite(L, R, D);
    }

    cout << "Yes\n";

    return 0;
}
