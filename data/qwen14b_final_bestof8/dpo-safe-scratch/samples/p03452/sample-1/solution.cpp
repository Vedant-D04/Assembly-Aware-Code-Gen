#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<int> par(n+1);
    vector<int> rank(n+1,1);
    for(int i=0;i<=n;i++){
        par[i] = i;
    }
    function<int(int)> find = [&](int x){
        return par[x] == x ? x : par[x] = find(par[x]);
    };
    function<bool(int,int)> unite = [&](int x,int y){
        x = find(x);
        y = find(y);
        if(x == y) return false;
        if(rank[x] < rank[y]) swap(x,y);
        par[y] = x;
        if(rank[x] == rank[y]) rank[x]++;
        return true;
    };
    unordered_map<int,int> diff;
    for(int i=0;i<m;i++){
        int l,r,d;
        cin >> l >> r >> d;
        if(diff.count(l)){
            int dx = d - diff[l];
            if(dx != 0){
                if(!unite(l,r)){
                    cout << "No\n";
                    return 0;
                }
            }
        }else{
            diff[l] = d;
            if(diff.count(r)){
                int dx = diff[r] - d;
                if(dx != 0){
                    if(!unite(l,r)){
                        cout << "No\n";
                        return 0;
                    }
                }
            }else{
                diff[r] = -d;
                unite(l,r);
            }
        }
    }
    cout << "Yes\n";
}
