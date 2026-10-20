#include <functional>
#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    vector<int> rank(N+1, 0);
    vector<int> parent(N+1, 0);
    vector<int> weight(N+1, 0);
    
    for(int i=1;i<=N;i++){
        parent[i] = i;
        weight[i] = 0;
    }
    
    std::function<int(int)> find = [&](int u) -> int {
        if(parent[u] == u) return u;
        int root = find(parent[u]);
        weight[u] += weight[parent[u]];
        return parent[u] = root;
    };
    
    auto unite = [&](int u, int v, int w){
        int ru = find(u), rv = find(v);
        if(ru == rv){
            if(weight[v] - weight[u] != w){
                cout << "No\n";
                exit(0);
            }
            return;
        }
        if(rank[ru] > rank[rv]){
            parent[rv] = ru;
            weight[rv] = weight[u] + w - weight[v];
        }else{
            parent[ru] = rv;
            weight[ru] = weight[v] - w - weight[u];
            if(rank[ru] == rank[rv]) rank[rv]++;
        }
    };
    
    for(int i=0;i<M;i++){
        int L, R, D;
        cin >> L >> R >> D;
        unite(L, R, D);
    }
    
    cout << "Yes\n";
    return 0;
}
