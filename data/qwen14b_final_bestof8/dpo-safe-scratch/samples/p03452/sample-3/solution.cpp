#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n,m;
    cin >> n >> m;
    
    vector<int> parent(n+1), rank(n+1,1);
    for(int i=1;i<=n;i++) parent[i] = i;
    
    function<int(int)> find = [&](int x){
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    };
    
    function<void(int,int)> merge = [&](int x,int y){
        int px = find(x), py = find(y);
        if(px==py) return;
        if(rank[px]<rank[py]) swap(px,py);
        parent[py] = px;
        rank[px] += rank[py];
    };
    
    map<pair<int,int>, int> dis;
    
    for(int i=0;i<m;i++){
        int l,r,d;
        cin >> l >> r >> d;
        pair<int,int> p = {l,r};
        if(dis.count(p)){
            if(dis[p]!=d) {
                cout << "No";
                return 0;
            }
        }else{
            dis[p] = d;
            merge(l,r);
        }
    }
    
    for(int i=1;i<=n;i++){
        parent[i] = find(i);
    }
    
    set<int> roots;
    for(int i=1;i<=n;i++) roots.insert(parent[i]);
    if(roots.size()>1) cout << "No";
    else cout << "Yes";
}
