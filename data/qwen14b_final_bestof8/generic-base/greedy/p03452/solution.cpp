#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<int> rank(n+1,0),parent(n+1);
    iota(parent.begin(),parent.end(),0);
    function<int(int)> find = [&](int x){
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    };
    auto unite = [&](int x,int y){
        x = find(x),y = find(y);
        if(x == y)return;
        if(rank[x] < rank[y])swap(x,y);
        parent[y] = x;
        if(rank[x] == rank[y])rank[x]++;
    };
    for(int i=0;i<m;i++){
        int l,r,d;
        cin >> l >> r >> d;
        int u = find(l),v = find(r);
        if(u == v){
            if(d != 0)cout << "No\n",exit(0);
        }else{
            parent[v] = u;
            rank[u] = max(rank[u],rank[v]+1);
        }
    }
    cout << "Yes\n";
}
