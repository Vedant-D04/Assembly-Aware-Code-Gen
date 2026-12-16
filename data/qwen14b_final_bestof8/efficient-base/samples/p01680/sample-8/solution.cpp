#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

struct DSU {
    vector<int> parent, rank;
    DSU(int n) : parent(n), rank(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int u) {
        return parent[u] == u ? u : parent[u] = find(parent[u]);
    }
    void unite(int u, int v) {
        u = find(u), v = find(v);
        if (u != v) {
            if (rank[u] > rank[v]) {
                parent[v] = u;
            } else {
                parent[u] = v;
                if (rank[u] == rank[v]) {
                    rank[v]++;
                }
            }
        }
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while(true){
        int N, M;
        cin >> N >> M;
        if(N==0 && M==0)break;
        DSU dsu(N+1);
        for(int i=0;i<M;i++){
            int a,b;
            cin >> a >> b;
            dsu.unite(a,b);
        }
        map<int,int> cnt;
        for(int i=1;i<=N;i++){
            cnt[dsu.find(i)]++;
        }
        long long ans = 1;
        for(auto &[_,size]:cnt){
            ans = ans * (1LL<<size) % MOD;
        }
        cout << ans << "\n";
    }
}
