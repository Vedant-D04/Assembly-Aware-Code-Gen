#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1);
    for(int i = 0; i < m; ++i){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<bool> visited(n + 1, false);
    vector<int> current = {1};
    visited[1] = true;

    int iterations = 0;
    bool will_stop = false;

    while(!will_stop){
        vector<int> next_level;
        will_stop = true;
        for(int v : current){
            for(int u : adj[v]){
                if(!visited[u]){
                    visited[u] = true;
                    next_level.push_back(u);
                    will_stop = false;
                }
            }
        }
        current = move(next_level);
        ++iterations;

        // Check if all vertices are visited
        if(accumulate(visited.begin() + 1, visited.end(), 0) == n){
            break;
        }

        // Check for cycles
        if(current.empty()){
            cout << -1 << '\n';
            return 0;
        }
    }

    cout << iterations - 1 << '\n';
}
