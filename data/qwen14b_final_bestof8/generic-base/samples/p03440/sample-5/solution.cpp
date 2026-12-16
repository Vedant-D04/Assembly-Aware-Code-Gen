#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> a(N);
    for(int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    vector<vector<int>> adj(N);
    for(int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    
    vector<bool> visited(N, false);
    vector<int> components;
    
    auto dfs = [&](auto&& self, int v) -> void {
        visited[v] = true;
        components.push_back(v);
        for(int u : adj[v]) {
            if(!visited[u]) {
                self(self, u);
            }
        }
    };
    
    long long cost = 0;
    for(int i = 0; i < N; ++i) {
        if(!visited[i]) {
            components.clear();
            dfs(dfs, i);
            if(components.size() > 1) {
                sort(components.begin(), components.end(), [&](int x, int y) { return a[x] < a[y]; });
                cost += a[components.front()];
            }
        }
    }
    
    if(cost == 0 && M != N-1) {
        cout << "Impossible";
    } else {
        cout << cost;
    }
    
    return 0;
}
