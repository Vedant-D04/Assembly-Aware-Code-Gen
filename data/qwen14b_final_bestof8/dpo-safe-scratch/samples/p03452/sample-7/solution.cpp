#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n,m;
    cin >> n >> m;
    vector<int> x(n+1, 0);
    vector<int> parent(n+1, -1);
    vector<int> rank(n+1, 0);

    auto find = [&](int u) {
        if(parent[u] == -1){
            return u;
        }
        return parent[u] = find(parent[u]);
    };

    auto unite = [&](int u, int v, int w) {
        u = find(u);
        v = find(v);
        if(u == v) return true;
        if(rank[u] < rank[v]){
            swap(u,v);
        }
        parent[v] = u;
        x[v] = x[u] + w;
        if(rank[u] == rank[v]) rank[u]++;
        return false;
    };

    bool ans = true;
    for(int i=0;i<m;i++){
        int l,r,d;
        cin >> l >> r >> d;
        if(unite(l,r,d)){
            ans = false;
        }
    }

    if(ans) cout << "Yes";
    else cout << "No";

    return 0;
}
