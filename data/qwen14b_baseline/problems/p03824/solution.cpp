#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> depth;
vector<int> subtree_size;
vector<int> centroid;
vector<bool> visited;

void dfs(int node, int parent) {
    subtree_size[node] = 1;
    depth[node] = depth[parent] + 1;
    for (int child : adj[node]) {
        if (child != parent && !visited[child]) {
            dfs(child, node);
            subtree_size[node] += subtree_size[child];
        }
    }
}

int find_centroid(int node, int parent, int total_size) {
    for (int child : adj[node]) {
        if (child != parent && !visited[child] && subtree_size[child] > total_size / 2) {
            return find_centroid(child, node, total_size);
        }
    }
    return node;
}

int decompose_tree(int node, int parent, int total_size) {
    dfs(node, parent);
    int centroid_node = find_centroid(node, parent, total_size);
    visited[centroid_node] = true;
    centroid.push_back(centroid_node);
    
    for (int child : adj[centroid_node]) {
        if (!visited[child]) {
            int child_centroid_depth = decompose_tree(child, centroid_node, subtree_size[child]);
            centroid_depth[centroid_node] = max(centroid_depth[centroid_node], child_centroid_depth + 1);
        }
    }
    return centroid_depth[centroid_node];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    
    adj.resize(N + 1);
    depth.resize(N + 1, 0);
    subtree_size.resize(N + 1, 0);
    centroid.resize(0);
    visited.resize(N + 1, false);
    
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    
    int result = decompose_tree(1, 0, N);
    cout << result << "\n";
    
    return 0;
}
