#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct UFDS {
    vector<int> parent, rank;
    UFDS(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (rank[x] < rank[y]) swap(x, y);
        parent[y] = x;
        if (rank[x] == rank[y]) ++rank[x];
        return true;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, M, K;
    cin >> N >> M >> K;
    vector<int> c(N);
    for(auto &x : c){
        cin >> x;
    }
    vector<vector<pair<int, int>>> adj(K + 1);
    for(int i = 0; i < M; ++i){
        int a, b, w;
        cin >> a >> b >> w;
        --a; --b;
        if(c[a] && c[b]){
            adj[c[a]].emplace_back(c[b], w);
            adj[c[b]].emplace_back(c[a], w);
        }else{
            int ca = c[a] ? c[a] : N + 1 + a;
            int cb = c[b] ? c[b] : N + 1 + b;
            adj[ca].emplace_back(cb, w);
            adj[cb].emplace_back(ca, w);
        }
    }
    vector<bool> used(K + 1, false);
    for(int i = 0; i < N; ++i){
        if(c[i]) used[c[i]] = true;
    }
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    for(int i = 1; i <= K; ++i){
        if(!used[i]) continue;
        for(auto [v, w] : adj[i]){
            pq.emplace(w, v);
        }
    }
    UFDS ufds(K + 1);
    ll ans = 0;
    int cnt = count(used.begin(), used.end(), true) - 1;
    while(!pq.empty()){
        auto [w, v] = pq.top();
        pq.pop();
        if(ufds.find(v) == 1) continue;
        if(ufds.unite(1, v)){
            ans += w;
            --cnt;
            if(cnt == 0) break;
            for(auto [nv, nw] : adj[v]){
                pq.emplace(nw, nv);
            }
        }
    }
    if(cnt > 0){
        cout << -1;
    }else{
        cout << ans;
    }
    return 0;
}
