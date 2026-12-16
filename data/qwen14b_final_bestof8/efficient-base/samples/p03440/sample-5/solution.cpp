#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 100000;

int parent[MAXN];
int rank[MAXN];

void init(int n) {
    for (int i = 0; i < n; ++i) {
        parent[i] = i;
        rank[i] = 0;
    }
}

int find(int x) {
    return parent[x] == x ? x : parent[x] = find(parent[x]);
}

bool unite(int x, int y) {
    x = find(x);
    y = find(y);
    if (x == y) return false;
    if (rank[x] < rank[y]) swap(x, y);
    parent[y] = x;
    if (rank[x] == rank[y]) ++rank[x];
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> a(n);
    for (auto &ai : a) cin >> ai;

    init(n);

    for (int i = 0; i < m; ++i) {
        int x, y;
        cin >> x >> y;
        unite(x, y);
    }

    vector<long long> components;
    for (int i = 0; i < n; ++i) {
        if (find(i) == i) {
            components.push_back(a[i]);
        }
    }

    if (components.size() > 1) {
        sort(components.begin(), components.end());
        long long total_cost = 0;
        for (size_t i = 1; i < components.size(); ++i) {
            total_cost += components[i - 1] + components[i];
        }
        cout << total_cost << '\n';
    } else {
        cout << "0\n";
    }

    return 0;
}
