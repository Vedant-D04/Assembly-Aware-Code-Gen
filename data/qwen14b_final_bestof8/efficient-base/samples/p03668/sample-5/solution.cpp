#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> parent(n + 1, -1);
    vector<vector<int>> children(n + 1);

    for(int i = 0; i < n - 1; ++i){
        int x, y;
        cin >> x >> y;
        children[x].push_back(y);
        children[y].push_back(x);
    }

    function<int(int, int)> dfs = [&](int node, int par) {
        parent[node] = par;
        int subtree_size = 1;
        for(int child : children[node]){
            if(child == par) continue;
            subtree_size += dfs(child, node);
        }
        return subtree_size;
    };

    dfs(1, -1);

    bool alice_wins = false;
    for(int i = 1; i <= n; ++i){
        if(parent[i] == -1) continue;
        int other_subtree_size = n - dfs(i, parent[i]);
        if(other_subtree_size % 2 == 1){
            alice_wins = true;
            break;
        }
    }

    cout << (alice_wins ? "Alice" : "Bob") << '\n';

    return 0;
}
