#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<vector<int>> adj(N + 1);
    for(int i = 0; i < M; ++i){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<bool> visited(N + 1, false);
    vector<int> current = {1};
    visited[1] = true;
    int iterations = 0;

    while(true){
        vector<int> found;
        for(int v : current){
            for(int u : adj[v]){
                if(!visited[u]){
                    visited[u] = true;
                    found.push_back(u);
                }
            }
        }
        if(found.empty()){
            break;
        }
        current = move(found);
        iterations++;
        if(current.size() == N){
            break;
        }
    }

    if(current.size() == N){
        cout << iterations << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}
