#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m, k;
    cin >> n >> m >> k;
    vector<int> c(n);
    for(auto &x: c) cin >> x;
    
    vector<vector<pair<int, int>>> adj(n);
    for(int i = 0; i < m; ++i){
        int a, b, w;
        cin >> a >> b >> w;
        --a, --b;
        adj[a].emplace_back(b, w);
        adj[b].emplace_back(a, w);
    }
    
    // Find the number of components in the original graph
    vector<bool> visited(n, false);
    function<void(int)> dfs = [&](int u){
        if(visited[u]) return;
        visited[u] = true;
        for(auto [v, w]: adj[u]){
            dfs(v);
        }
    };
    
    int num_components = 0;
    for(int i = 0; i < n; ++i){
        if(!visited[i]){
            ++num_components;
            dfs(i);
        }
    }
    
    // If the number of components is more than K, then it's impossible to paint the graph
    // such that there's an edge between any two colors.
    if(num_components > k){
        cout << -1 << '\n';
        return 0;
    }
    
    // Create a new graph where each color is a node.
    // Each edge in the new graph corresponds to an edge in the original graph,
    // but instead of connecting vertices, it connects colors.
    vector<vector<pair<int, int>>> new_adj(k);
    vector<int> color_count(k, 0);
    
    for(int i = 0; i < n; ++i){
        if(c[i] == 0) continue;
        --c[i];
        ++color_count[c[i]];
    }
    
    // If any color has no vertices assigned to it, then it's impossible to connect all colors.
    for(int i = 0; i < k; ++i){
        if(color_count[i] == 0){
            cout << -1 << '\n';
            return 0;
        }
    }
    
    for(int i = 0; i < m; ++i){
        int a, b, w;
        cin >> a >> b >> w;
        --a, --b;
        if(c[a] == 0 || c[b] == 0) continue;
        --c[a], --c[b];
        new_adj[c[a]].emplace_back(c[b], w);
        new_adj[c[b]].emplace_back(c[a], w);
    }
    
    // Now we need to find the minimum spanning tree of the new graph.
    // We can use Kruskal's algorithm.
    vector<tuple<int, int, int>> edges;
    for(int i = 0; i < k; ++i){
        for(auto [j, w]: new_adj[i]){
            if(i < j){
                edges.emplace_back(w, i, j);
            }
        }
    }
    
    sort(edges.begin(), edges.end());
    
    vector<int> parent(k), rank(k, 0);
    for(int i = 0; i < k; ++i) parent[i] = i;
    
    function<int(int)> find = [&](int u){
        if(parent[u] != u){
            parent[u] = find(parent[u]);
        }
        return parent[u];
    };
    
    function<void(int, int)> merge = [&](int u, int v){
        int pu = find(u), pv = find(v);
        if(pu == pv) return;
        if(rank[pu] > rank[pv]){
            parent[pv] = pu;
        }else if(rank[pu] < rank[pv]){
            parent[pu] = pv;
        }else{
            parent[pv] = pu;
            ++rank[pu];
        }
    };
    
    ll min_cost = 0;
    int num_edges = 0;
    for(auto [w, u, v]: edges){
        if(find(u) != find(v)){
            merge(u, v);
            min_cost += w;
            ++num_edges;
            if(num_edges == k - 1) break;
        }
    }
    
    // If we haven't added k-1 edges, then the graph is not connected.
    if(num_edges != k - 1){
        cout << -1 << '\n';
    }else{
        cout << min_cost << '\n';
    }
    
    return 0;
}
