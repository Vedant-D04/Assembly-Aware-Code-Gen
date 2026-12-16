#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> grundy;

int dfs(int u, int p) {
    if (adj[u].size() == 1 && adj[u][0] == p) {
        grundy[u] = 0;
        return 0;
    }
    
    vector<int> values;
    for (int v : adj[u]) {
        if (v == p) continue;
        values.push_back(dfs(v, u));
    }
    
    sort(values.begin(), values.end());
    int mex = 0;
    for (int val : values) {
        if (val == mex) ++mex;
    }
    
    grundy[u] = mex;
    return mex;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    
    adj.resize(N + 1);
    grundy.resize(N + 1);
    
    for (int i = 0; i < N - 1; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    
    dfs(1, -1);
    
    if (grundy[1] > 0) {
        cout << "Alice\n";
    } else {
        cout << "Bob\n";
    }
    
    return 0;
}
