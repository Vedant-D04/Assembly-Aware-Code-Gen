#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

// Fast exponentiation under modulo
ll power(ll base, ll exp) {
    ll result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1)
            result = (result * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return result;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    while(cin >> N >> M){
        if(N == 0 && M == 0)
            break;
        
        // Adjacency list for the graph
        vector<vector<int>> adj(N + 1);
        for(int i = 0; i < M; ++i){
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        
        // Visited array to keep track of visited nodes
        vector<bool> visited(N + 1, false);
        
        // To store the sizes of connected components
        vector<ll> component_sizes;
        
        // DFS to find all connected components
        function<void(int)> dfs = [&](int node) -> void {
            visited[node] = true;
            ll component_size = 1;
            for(int neighbor : adj[node]){
                if(!visited[neighbor]){
                    dfs(neighbor);
                    component_size++;
                }
            }
            component_sizes.push_back(component_size);
        };
        
        // Find all components
        for(int i = 1; i <= N; ++i){
            if(!visited[i])
                dfs(i);
        }
        
        // Calculate the number of essentially different characters
        ll result = 0;
        for(ll size : component_sizes){
            result = (result + power(2, size)) % MOD;
        }
        
        cout << result << "\n";
    }
    
    return 0;
}
