#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> values(N);
    for(int &value : values) {
        cin >> value;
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
    
    auto dfs = [&](auto &&self, int node) -> void {
        visited[node] = true;
        for(int neighbor : adj[node]) {
            if(!visited[neighbor]) {
                self(self, neighbor);
            }
        }
    };
    
    int components = 0;
    long long total_cost = 0;
    
    for(int i = 0; i < N; ++i) {
        if(!visited[i]) {
            components++;
            dfs(dfs, i);
        }
    }
    
    if(components == 1) {
        cout << "0" << endl;
        return 0;
    }
    
    if(M >= N - 1) {
        cout << "Impossible" << endl;
        return 0;
    }
    
    for(int i = 0; i < N; ++i) {
        if(!visited[i]) {
            pq.push({values[i], i});
        }
    }
    
    while(pq.size() > 1) {
        auto [cost1, node1] = pq.top(); pq.pop();
        auto [cost2, node2] = pq.top(); pq.pop();
        
        total_cost += cost1 + cost2;
        pq.push({cost1 + cost2, -1});
    }
    
    cout << total_cost << endl;
    
    return 0;
}
