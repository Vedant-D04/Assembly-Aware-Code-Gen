#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<pair<int, int>> edges(n-1);
    for(auto &e : edges){
        cin >> e.first >> e.second;
    }
    vector<pair<int, int>> queries(q);
    for(auto &q : queries){
        cin >> q.first >> q.second;
    }

    // Build adjacency list
    vector<vector<int>> adj(n);
    for(const auto &e : edges){
        adj[e.first-1].push_back(e.second-1);
        adj[e.second-1].push_back(e.first-1);
    }

    // Propagate updates using BFS
    vector<int> cnt(n);
    for(const auto &q : queries){
        cnt[q.first-1] += q.second;
    }

    vector<int> dist(n, -1);
    queue<int> que;
    dist[0] = 0;
    que.push(0);

    while(!que.empty()){
        int v = que.front();
        que.pop();
        for(int nv : adj[v]){
            if(dist[nv] != -1) continue;
            dist[nv] = dist[v] + 1;
            cnt[nv] += cnt[v];
            que.push(nv);
        }
    }

    // Output results
    for(int i = 0; i < n; ++i){
        if(i > 0) cout << ' ';
        cout << cnt[i];
    }
    cout << '\n';
    return 0;
}
