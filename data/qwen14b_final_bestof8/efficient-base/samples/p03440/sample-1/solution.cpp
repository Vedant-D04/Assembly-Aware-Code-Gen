#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    
    vector<int> a(n);
    for(int &x : a) cin >> x;
    
    vector<vector<int>> adj(n);
    for(int i=0; i<m; ++i){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    vector<bool> visited(n, false);
    vector<int> component;
    
    function<void(int)> dfs = [&](int node){
        visited[node] = true;
        component.push_back(node);
        for(int neighbor : adj[node]){
            if(!visited[neighbor]){
                dfs(neighbor);
            }
        }
    };
    
    int components = 0;
    long long min_cost = 0;
    priority_queue<int, vector<int>, greater<>> pq;
    
    for(int i=0; i<n; ++i){
        if(!visited[i]){
            components++;
            component.clear();
            dfs(i);
            int csize = component.size();
            for(int node : component){
                pq.push(a[node]);
            }
            if(csize > 1){
                pq.pop();
                while(!pq.empty()){
                    min_cost += pq.top();
                    pq.pop();
                }
            }
        }
    }
    
    if(components == 1){
        cout << "0\n";
    }else if(components - 1 > pq.size()){
        cout << "Impossible\n";
    }else{
        while(components - 1 > 0){
            min_cost += pq.top();
            pq.pop();
            components--;
        }
        cout << min_cost << "\n";
    }
    
    return 0;
}
