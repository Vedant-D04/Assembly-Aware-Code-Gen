#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct UF {
    vector<int> parent;
    vector<int> size;

    UF(int n) : parent(n), size(n, 1) {
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) {
            return false;
        }
        if (size[x] < size[y]) {
            swap(x, y);
        }
        parent[y] = x;
        size[x] += size[y];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<ll> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    UF uf(N);

    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        uf.unite(x, y);
    }

    vector<ll> component_min_cost(N, LLONG_MAX);
    for (int i = 0; i < N; ++i) {
        int root = uf.find(i);
        component_min_cost[root] = min(component_min_cost[root], a[i]);
    }

    int components = 0;
    ll total_cost = 0;
    for (int i = 0; i < N; ++i) {
        if (component_min_cost[i] != LLONG_MAX) {
            ++components;
            total_cost += component_min_cost[i];
        }
    }

    if (components > 1) {
        cout << "Impossible\n";
    } else {
        cout << total_cost << '\n';
    }

    return 0;
}
