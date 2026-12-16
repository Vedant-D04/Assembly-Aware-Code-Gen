#include <iostream>
#include <vector>
#include <queue>
#include <limits>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> values(N);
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
    
    vector<bool> visited(N, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    
    auto add_to_pq = [&](int node) {
        if(!visited[node]) {
            visited[node] = true;
            for(int neighbor : adj[node]) {
                pq.emplace(values[neighbor], neighbor);
            }
        }
    };
    
    long long total_cost = 0;
    int components = N;
    
    // Start with any node, let's say node 0
    add_to_pq(0);
    --components;
    
    while(!pq.empty()) {
        int value = pq.top().first;
        int node = pq.top().second;
        pq.pop();
        
        if(!visited[node]) {
            total_cost += value;
            --components;
            add_to_pq(node);
        }
    }
    
    if(components > 1) {
        cout << "Impossible\n";
    } else {
        cout << total_cost << "\n";
    }
    
    return 0;
}
