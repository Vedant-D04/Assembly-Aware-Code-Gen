#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    vector<int> a(N);
    for(int &x: a) cin >> x;

    vector<vector<int>> adj(N);
    for(int i=0; i<M; i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Check if the forest is already connected
    vector<bool> visited(N, false);
    queue<int> q;
    q.push(0);
    visited[0] = true;
    int components = 1;

    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int v: adj[u]){
            if(!visited[v]){
                visited[v] = true;
                q.push(v);
            }
        }
    }

    for(bool x: visited){
        if(!x) components++;
    }

    if(components > 1 && N != components){
        cout << "Impossible\n";
        return 0;
    }

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    for(int i=0; i<N; i++){
        if(!visited[i]){
            pq.push({a[i], i});
        }
    }

    long long ans = 0;
    while(!pq.empty() && pq.size() > 1){
        auto [val1, node1] = pq.top(); pq.pop();
        auto [val2, node2] = pq.top(); pq.pop();
        ans += val1 + val2;
        visited[node1] = true;
        visited[node2] = true;
    }

    if(pq.size() == 1){
        ans += pq.top().first;
    }

    cout << ans << "\n";
    return 0;
}
