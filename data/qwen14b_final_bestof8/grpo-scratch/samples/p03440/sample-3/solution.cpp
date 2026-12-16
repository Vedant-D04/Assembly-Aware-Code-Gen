#include <iostream>
#include <vector>
#include <queue>
#include <limits>

using namespace std;

typedef long long ll;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<ll> values(N);
    for(int i = 0; i < N; ++i) {
        cin >> values[i];
    }
    
    vector<vector<int>> adj(N);
    for(int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    
    // To keep track of connected components
    vector<bool> visited(N, false);
    vector<ll> min_cost_to_connect(N, numeric_limits<ll>::max());
    
    auto bfs = [&](int start) {
        queue<int> q;
        q.push(start);
        visited[start] = true;
        
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
        pq.push({values[start], start});
        
        while(!q.empty()) {
            int node = q.front();
            q.pop();
            
            for(int neighbor : adj[node]) {
                if(!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                    pq.push({values[neighbor], neighbor});
                }
            }
        }
        
        return pq.top().first;
    };
    
    ll total_cost = 0;
    for(int i = 0; i < N; ++i) {
        if(!visited[i]) {
            ll cost = bfs(i);
            if(cost == numeric_limits<ll>::max()) {
                cout << "Impossible" << endl;
                return 0;
            }
            total_cost += cost;
        }
    }
    
    cout << total_cost << endl;
    return 0;
}
