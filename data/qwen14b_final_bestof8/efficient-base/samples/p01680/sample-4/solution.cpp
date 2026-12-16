#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

struct UnionFind {
    vector<int> parent;
    vector<int> rank;
    UnionFind(int n) : parent(n), rank(n, 0) {
        for(int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    void unite(int x, int y) {
        x = find(x), y = find(y);
        if(x == y) return;
        if(rank[x] < rank[y]) swap(x, y);
        parent[y] = x;
        if(rank[x] == rank[y]) rank[x]++;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while(true){
        int N, M;
        cin >> N >> M;
        if(N == 0 && M == 0) break;

        UnionFind uf(N);
        for(int i = 0; i < M; ++i){
            int a, b;
            cin >> a >> b;
            --a, --b;
            uf.unite(a, b);
        }

        map<int, int> group_size;
        for(int i = 0; i < N; ++i){
            int root = uf.find(i);
            group_size[root]++;
        }

        long long result = 1;
        for(auto& [root, size] : group_size){
            result = (result * (1LL << size)) % MOD;
        }

        cout << result << '\n';
    }
}
