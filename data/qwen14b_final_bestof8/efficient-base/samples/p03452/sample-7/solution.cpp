#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> rank(n + 1, 1);
    vector<int> parent(n + 1);
    iota(parent.begin(), parent.end(), 0);
    function<int(int)> find = [&](int u){
        if(u != parent[u]){
            parent[u] = find(parent[u]);
        }
        return parent[u];
    };
    function<bool(int, int, int)> union_set = [&](int u, int v, int d){
        int root_u = find(u);
        int root_v = find(v);
        if(root_u == root_v){
            return (d == 0);
        }
        if(rank[root_u] > rank[root_v]){
            swap(root_u, root_v);
        }
        parent[root_u] = root_v;
        rank[root_v] += rank[root_u];
        return true;
    };
    bool consistent = true;
    for(int i = 0; i < m; ++i){
        int l, r, d;
        cin >> l >> r >> d;
        if(!union_set(l, r, d)){
            consistent = false;
            break;
        }
    }
    cout << (consistent ? "Yes\n" : "No\n");
    return 0;
}
