#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m;
    cin >> n >> m;
    
    vector<int> rank(n+1, 0), parent(n+1, 0);
    for(int i=1;i<=n;i++){
        parent[i] = i;
    }
    
    auto find = [&](int x){
        if(x != parent[x]){
            parent[x] = find(parent[x]);
        }
        return parent[x];
    };
    
    auto unite = [&](int x, int y, int diff){
        int rx = find(x), ry = find(y);
        if(rx == ry){
            // check if the difference is consistent
            if(rank[rx] != rank[ry]){
                cout << "No\n";
                return false;
            }
        } else {
            parent[rx] = ry;
            rank[ry] = rank[rx] + diff;
        }
        return true;
    };
    
    bool possible = true;
    for(int i=0;i<m;i++){
        int l, r, d;
        cin >> l >> r >> d;
        if(!unite(l, r, d)){
            possible = false;
            break;
        }
    }
    
    if(possible){
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    
    return 0;
}
