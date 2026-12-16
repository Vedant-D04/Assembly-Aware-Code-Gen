#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

struct UnionFind {
    vector<int> parent, rank;
    
    UnionFind(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    
    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX == rootY) return;
        if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    while (true) {
        int N, M;
        cin >> N >> M;
        if (N == 0 && M == 0) break;
        
        // Initialize Union-Find structure
        UnionFind uf(1 << N);
        
        // Read special pairs
        vector<pair<int, int>> specialPairs;
        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            specialPairs.emplace_back(a, b);
        }
        
        // Process each special pair
        for (const auto& [a, b] : specialPairs) {
            for (int mask = 0; mask < (1 << N); ++mask) {
                if ((mask & (1 << (a - 1))) && !(mask & (1 << (b - 1)))) {
                    int newMask = mask | (1 << (b - 1));
                    uf.unite(mask, newMask);
                }
            }
        }
        
        // Count unique roots
        unordered_set<int> uniqueRoots;
        for (int mask = 0; mask < (1 << N); ++mask) {
            uniqueRoots.insert(uf.find(mask));
        }
        
        cout << uniqueRoots.size() % MOD << "\n";
    }
    
    return 0;
}
