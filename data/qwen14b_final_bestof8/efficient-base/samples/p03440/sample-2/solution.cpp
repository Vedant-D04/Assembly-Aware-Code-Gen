#include <bits/stdc++.h>
using namespace std;

struct UF {
    vector<int> par, sz;
    UF(int n) : par(n), sz(n, 1) {
        iota(par.begin(), par.end(), 0);
    }
    int find(int x) {
        return par[x] == x ? x : par[x] = find(par[x]);
    }
    bool unite(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return false;
        if (sz[x] < sz[y]) swap(x, y);
        par[y] = x;
        sz[x] += sz[y];
        return true;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, M;
    cin >> N >> M;
    
    vector<long long> a(N);
    for(auto &x : a) cin >> x;
    
    UF uf(N);
    for(int i=0;i<M;++i){
        int x, y;
        cin >> x >> y;
        uf.unite(x, y);
    }
    
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    for(int i=0;i<N;++i){
        if(uf.find(i) == i){
            pq.emplace(a[i], i);
        }
    }
    
    long long ans = 0;
    while(pq.size() > 1){
        auto [a1, r1] = pq.top(); pq.pop();
        auto [a2, r2] = pq.top(); pq.pop();
        ans += a1 + a2;
        uf.unite(r1, r2);
        if(uf.find(r1) == r1){
            pq.emplace(a1 + a2, r1);
        }
    }
    
    if(pq.size() == 1){
        cout << ans << '\n';
    }else{
        cout << "Impossible\n";
    }
    
    return 0;
}
