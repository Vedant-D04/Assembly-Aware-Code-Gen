#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Edge {
    int u, v;
    ll w;
};

bool operator<(const Edge &a, const Edge &b) {
    return a.w < b.w;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Q;
    cin >> N >> Q;

    vector<Edge> edges;

    for (int i = 0; i < Q; ++i) {
        int A, B, C;
        cin >> A >> B >> C;
        for (int j = 0; j < N; ++j) {
            edges.push_back({A % N, B % N, C});
            edges.push_back({B % N, (A + 1) % N, C + 1});
            edges.push_back({(A + 1) % N, (B + 1) % N, C + 2});
            edges.push_back({(B + 1) % N, (A + 2) % N, C + 3});
            edges.push_back({(A + 2) % N, (B + 2) % N, C + 4});
            edges.push_back({(B + 2) % N, (A + 3) % N, C + 5});
            edges.push_back({(A + 3) % N, (B + 3) % N, C + 6});
            A++, B++;
        }
    }

    sort(edges.begin(), edges.end());

    vector<int> parent(N);
    iota(parent.begin(), parent.end(), 0);

    function<int(int)> find = [&](int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    };

    ll mst_weight = 0;
    int edges_used = 0;

    for (const auto &edge : edges) {
        int root_u = find(edge.u);
        int root_v = find(edge.v);
        if (root_u != root_v) {
            parent[root_u] = root_v;
            mst_weight += edge.w;
            edges_used++;
            if (edges_used == N - 1) {
                break;
            }
        }
    }

    cout << mst_weight << '\n';

    return 0;
}
