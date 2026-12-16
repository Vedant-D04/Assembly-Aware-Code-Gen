#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    vector<int> rank(N+1, 1);
    vector<ll> parent(N+1);
    for(int i=1;i<=N;++i){
        parent[i] = i;
    }
    
    auto find = [&](auto &&find, int u) -> ll {
        return parent[u] == u ? u : parent[u] = find(find, parent[u]);
    };
    
    auto unite = [&](int u, int v, ll d){
        ll pu = find(find, u);
        ll pv = find(find, v);
        if(pu == pv){
            return;
        }
        if(rank[pu] > rank[pv]){
            parent[pv] = pu;
            ll diff = d - (parent[v] - parent[u]);
            parent[v] = parent[u] + diff;
        }else{
            parent[pu] = pv;
            ll diff = d - (parent[u] - parent[v]);
            parent[u] = parent[v] - diff;
            if(rank[pu] == rank[pv]){
                rank[pv]++;
            }
        }
    };
    
    bool flag = true;
    for(int i=0;i<M;++i){
        int L, R;
        ll D;
        cin >> L >> R >> D;
        ll pu = find(find, L);
        ll pv = find(find, R);
        if(pu == pv){
            if(D != (parent[R] - parent[L])){
                flag = false;
                break;
            }
        }else{
            unite(L, R, D);
        }
    }
    if(flag){
        cout << "Yes\n";
    }else{
        cout << "No\n";
    }
    
    return 0;
}
