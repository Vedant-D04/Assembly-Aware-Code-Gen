#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    
    vector<vector<int>> adj(N + 1);
    for(int i = 0; i < N - 1; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    
    vector<bool> visited(N + 1, false);
    queue<int> q;
    q.push(1);
    visited[1] = true;
    int size_of_component = 1;
    
    while(!q.empty()) {
        int node = q.front();
        q.pop();
        
        for(auto &neighbor : adj[node]) {
            if(!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
                size_of_component++;
            }
        }
    }
    
    // If the size of the component containing vertex 1 is odd, Alice wins.
    // Otherwise, Bob wins.
    if(size_of_component % 2 == 1) {
        cout << "Alice";
    } else {
        cout << "Bob";
    }
    
    return 0;
}
