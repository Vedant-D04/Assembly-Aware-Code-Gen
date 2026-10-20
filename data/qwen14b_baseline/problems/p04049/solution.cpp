#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2000;
vector<int> adj[MAXN];
int depth[MAXN], parent[MAXN];

void dfs(int node, int par) {
    parent[node] = par;
    for (int child : adj[node]) {
        if (child != par) {
            depth[child] = depth[node] + 1;
            dfs(child, node);
        }
    }
}

int find_farthest(int start) {
    int farthest = start, max_depth = 0;
    queue<int> q;
    q.push(start);
    vector<bool> visited(MAXN, false);
    visited[start] = true;
    
    while (!q.empty()) {
        int node = q.front();
        q.pop();
        if (depth[node] > max_depth) {
            max_depth = depth[node];
            farthest = node;
        }
        for (int child : adj[node]) {
            if (!visited[child]) {
                visited[child] = true;
                q.push(child);
            }
        }
    }
    return farthest;
}

int main() {
    int N, K;
    cin >> N >> K;
    
    for (int i = 0; i < N - 1; ++i) {
        int A, B;
        cin >> A >> B;
        adj[A].push_back(B);
        adj[B].push_back(A);
    }
    
    // Step 1: Find one end of the longest path
    dfs(1, 0);
    int u = find_farthest(1);
    
    // Step 2: Find the other end of the longest path
    dfs(u, 0);
    int v = find_farthest(u);
    
    // Step 3: Calculate the diameter
    int diameter = depth[v];
    
    // If the diameter is already <= K, no removal is needed
    if (diameter <= K) {
        cout << 0 << endl;
        return 0;
    }
    
    // Step 4: Find the center(s) of the longest path
    vector<int> path;
    while (u != v) {
        path.push_back(u);
        if (depth[u] > depth[v]) {
            u = parent[u];
        } else {
            v = parent[v];
        }
    }
    path.push_back(u);
    
    // The number of vertices to remove is the size of the path minus K
    int vertices_to_remove = path.size() - K;
    cout << vertices_to_remove << endl;
    
    return 0;
}
