#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n,m;
    cin >> n >> m;
    vector<int> parent(n+1);
    vector<int> rank(n+1,0);
    for(int i=1;i<=n;i++) parent[i]=i;
    function<int(int)> find = [&](int x){
        if(parent[x]==x) return x;
        return parent[x] = find(parent[x]);
    };
    function<bool(int,int,int)> unite = [&](int x,int y,int d){
        x = find(x),y = find(y);
        if(x==y){
            if(d!=0) return false;
            else return true;
        }
        if(rank[x]>rank[y]) swap(x,y);
        parent[x] = y;
        if(rank[x]==rank[y]) rank[y]++;
        return true;
    };
    while(m--){
        int l,r,d;
        cin >> l >> r >> d;
        if(!unite(l,r,d)){
            cout << "No\n";
            return 0;
        }
    }
    cout << "Yes\n";
}
