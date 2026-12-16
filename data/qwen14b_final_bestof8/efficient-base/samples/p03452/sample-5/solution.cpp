#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, M;
    cin >> N >> M;
    
    vector<ll> rank(N+1, 0);
    vector<ll> parent(N+1, 0);
    vector<ll> weight(N+1, 0);
    
    for(int i=1; i<=N; ++i){
        parent[i] = i;
    }
    
    auto find = [&](int x) -> int {
        if(parent[x] != x){
            int root = find(parent[x]);
            weight[x] += weight[parent[x]];
            parent[x] = root;
        }
        return parent[x];
    };
    
    auto unite = [&](int x, int y, int w) -> bool {
        int rx = find(x);
        int ry = find(y);
        
        if(rx == ry){
            if(weight[x] - weight[y] != w){
                return false;
            }
            return true;
        }
        
        if(rank[rx] > rank[ry]){
            parent[ry] = rx;
            weight[ry] = weight[x] - weight[y] + w;
        } else {
            parent[rx] = ry;
            weight[rx] = weight[y] - weight[x] - w;
            if(rank[rx] == rank[ry]){
                rank[ry]++;
            }
        }
        return true;
    };
    
    bool consistent = true;
    for(int i=0; i<M; ++i){
        int L, R, D;
        cin >> L >> R >> D;
        if(!unite(L, R, D)){
            consistent = false;
        }
    }
    
    if(consistent){
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    
    return 0;
}
