#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    vector<vector<int>> adj(N);
    for(int i = 0; i < N-1; ++i){
        int a, b;
        cin >> a >> b;
        --a; --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<pair<int, int>> updates(Q);
    for(int i = 0; i < Q; ++i){
        int p, x;
        cin >> p >> x;
        --p;
        updates[i] = {p, x};
    }

    vector<int> enter(N), leave(N), timer(1), val(N);
    function<void(int, int)> dfs = [&](int u, int parent){
        enter[u] = timer[0];
        for(auto v : adj[u]){
            if(v == parent) continue;
            dfs(v, u);
        }
        leave[u] = timer[0]++;
    };

    dfs(0, -1);

    for(auto [p, x] : updates){
        val[enter[p]] += x;
        if(leave[p]+1 < N)
            val[leave[p]+1] -= x;
    }

    for(int i = 1; i < N; ++i)
        val[i] += val[i-1];

    for(int i = 0; i < N; ++i)
        cout << val[i] << (i==N-1?"\n":" ");
}
