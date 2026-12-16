#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n,m;
    cin >> n >> m;
    vector<int> rank(n+1, 1);
    vector<int> parent(n+1);
    iota(parent.begin(), parent.end(), 0);

    auto find = [&](auto&& find, int v) -> int {
        return parent[v] == v ? v : parent[v] = find(find, parent[v]);
    };

    auto merge = [&](int u, int v){
        int pu = find(find, u), pv = find(find, v);
        if(pu == pv)return false;
        if(rank[pu] > rank[pv])swap(pu, pv);
        parent[pu] = pv;
        if(rank[pu] == rank[pv])rank[pv]++;
        return true;
    };

    bool possible = true;
    for(int i=0;i<m;i++){
        int l,r,d;
        cin >> l >> r >> d;
        int pl = find(find, l), pr = find(find, r);
        if(pl == pr){
            int dist = 0;
            for(;l != pl; l = parent[l]){
                dist += rank[l];
            }
            for(;r != pr; r = parent[r]){
                dist -= rank[r];
            }
            if(dist != d){
                possible = false;
                break;
            }
        }else{
            if(merge(l, r)){
                parent[pl] = pr;
                rank[pr] += rank[pl];
            }
        }
    }

    cout << (possible ? "Yes" : "No") << "\n";
}
