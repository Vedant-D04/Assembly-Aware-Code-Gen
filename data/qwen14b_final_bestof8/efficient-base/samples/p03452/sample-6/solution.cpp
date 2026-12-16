#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> rank(N+1, 0);
    vector<ll> parent(N+1, 0);

    function<int(int)> find = [&](int u){
        if(parent[u] == u) return u;
        return parent[u] = find(parent[u]);
    };

    function<void(int, int, ll)> unite = [&](int u, int v, ll w){
        int ru = find(u), rv = find(v);
        if(ru == rv) return;
        if(rank[ru] < rank[rv]){
            swap(ru, rv);
            swap(u, v);
            w = -w;
        }
        parent[rv] = ru;
        if(rank[ru] == rank[rv]) rank[ru]++;
        parent[v] = parent[u] + w;
    };

    function<bool(int, int, ll)> check = [&](int u, int v, ll w){
        int ru = find(u), rv = find(v);
        if(ru == rv) return parent[v] - parent[u] == w;
        return true;
    };

    for(int i=1;i<=N;i++){
        parent[i] = i;
    }

    bool consistent = true;
    for(int i=0;i<M;i++){
        int L, R;
        ll D;
        cin >> L >> R >> D;
        if(!check(L, R, D)){
            consistent = false;
            break;
        }
        unite(L, R, D);
    }

    cout << (consistent ? "Yes" : "No") << '\n';

    return 0;
}
