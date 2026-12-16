#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> a(N);
    for(int &x : a) cin >> x;

    vector<vector<int>> adj(N);
    for(int i=0; i<M; ++i){
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<bool> visited(N, false);
    vector<int> components;
    function<void(int)> dfs = [&](int u){
        visited[u] = true;
        for(int v : adj[u]){
            if(!visited[v]) dfs(v);
        }
    };

    for(int i=0; i<N; ++i){
        if(!visited[i]){
            components.push_back(i);
            dfs(i);
        }
    }

    if(components.size() == 1){
        cout << "0\n";
        return 0;
    }

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    for(int c : components){
        pq.emplace(a[c], c);
    }

    long long cost = 0;
    while(pq.size() > 1){
        auto [min1, u1] = pq.top(); pq.pop();
        auto [min2, u2] = pq.top(); pq.pop();
        cost += min1 + min2;
        pq.emplace(min1 + min2, -1);
    }

    cout << cost << "\n";

    return 0;
}
