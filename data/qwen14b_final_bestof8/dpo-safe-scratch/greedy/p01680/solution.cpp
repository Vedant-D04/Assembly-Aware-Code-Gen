#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int find(vector<int> &parent, int x) {
    if (parent[x] != x) parent[x] = find(parent, parent[x]);
    return parent[x];
}

void unite(vector<int> &parent, vector<int> &rank, int x, int y) {
    x = find(parent, x);
    y = find(parent, y);
    if (x == y) return;
    if (rank[x] < rank[y]) swap(x, y);
    parent[y] = x;
    if (rank[x] == rank[y]) rank[x]++;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    while (true) {
        int N, M;
        cin >> N >> M;
        if (N == 0 && M == 0) break;
        
        vector<int> parent(N + 1), rank(N + 1, 0);
        for (int i = 1; i <= N; ++i) parent[i] = i;
        
        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            unite(parent, rank, a, b);
        }
        
        unordered_set<int> unique_roots;
        for (int i = 1; i <= N; ++i) {
            unique_roots.insert(find(parent, i));
        }
        
        long long result = 1;
        for (auto root : unique_roots) {
            int size = 0;
            for (int i = 1; i <= N; ++i) {
                if (find(parent, i) == root) size++;
            }
            result = (result * (1LL << size)) % MOD;
        }
        
        cout << result << "\n";
    }
    
    return 0;
}
