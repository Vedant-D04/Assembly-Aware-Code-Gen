#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    
    vector<vector<int>> adj(N+1);
    for(int i=0;i<N-1;i++){
        int x,y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    
    // Function to find the size of the subtree rooted at node
    function<int(int,int)> dfs = [&](int u, int p) -> int {
        int sz = 1;
        for(int v : adj[u]){
            if(v != p){
                sz += dfs(v,u);
            }
        }
        return sz;
    };
    
    // Find the size of the subtree rooted at vertex 1
    int size_of_subtree = dfs(1,-1);
    
    // If the size of the subtree rooted at vertex 1 is odd, Alice wins
    if(size_of_subtree % 2 == 1){
        cout << "Alice" << endl;
    } else {
        cout << "Bob" << endl;
    }
}
