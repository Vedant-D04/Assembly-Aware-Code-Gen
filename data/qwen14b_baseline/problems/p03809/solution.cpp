#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> A;
vector<bool> visited;

bool dfs(int u, int parent) {
    visited[u] = true;
    bool isLeaf = (adj[u].size() == 1 && u != 1);
    if (isLeaf) {
        return A[u] > 0;
    }
    long long sum = 0;
    for (int v : adj[u]) {
        if (v != parent) {
            if (!dfs(v, u)) return false;
            sum += A[v];
        }
    }
    if (sum % 2 != A[u]) return false;
    A[u] = sum / 2;
    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    cin >> N;
    A.resize(N + 1);
    for(int i = 1; i <= N; ++i){
        cin >> A[i];
    }
    adj.resize(N + 1);
    for(int i = 0; i < N - 1; ++i){
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    visited.resize(N + 1, false);
    if(dfs(1, -1)){
        cout << "YES\n";
    }else{
        cout << "NO\n";
    }
    return 0;
}
