#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for(int i = 0; i < n - 1; ++i){
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<int> depth(n + 1, 0);
    vector<int> parent(n + 1, 0);
    function<void(int, int)> dfs = [&](int node, int par){
        parent[node] = par;
        for(int child : adj[node]){
            if(child != par){
                depth[child] = depth[node] + 1;
                dfs(child, node);
            }
        }
    };
    dfs(1, 0);

    int max_depth = 0;
    int farthest_node = 1;
    for(int i = 1; i <= n; ++i){
        if(depth[i] > max_depth){
            max_depth = depth[i];
            farthest_node = i;
        }
    }

    fill(depth.begin(), depth.end(), 0);
    dfs(farthest_node, 0);
    max_depth = 0;
    for(int i = 1; i <= n; ++i){
        max_depth = max(max_depth, depth[i]);
    }

    if(max_depth % 2 == 1){
        cout << "Alice\n";
    } else {
        cout << "Bob\n";
    }

    return 0;
}
