#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    
    vector<bool> visited(N, false);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    
    // Find all the trees in the forest
    vector<int> tree_sizes;
    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            int size = 0;
            queue<int> q;
            q.push(i);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                if (!visited[u]) {
                    visited[u] = true;
                    size++;
                    for (int v : adj[u]) {
                        q.push(v);
                    }
                }
            }
            tree_sizes.push_back(size);
        }
    }
    
    // If there's only one tree, the graph is already connected
    if (tree_sizes.size() == 1) {
        cout << 0 << endl;
        return 0;
    }
    
    // If there are more than N-1 trees, it's impossible to connect them all
    if (tree_sizes.size() > N - 1) {
        cout << "Impossible" << endl;
        return 0;
    }
    
    // Calculate the minimum cost to connect all trees
    long long min_cost = 0;
    for (int i = 0; i < N; ++i) {
        pq.push({a[i], i});
    }
    
    for (int i = 0; i < tree_sizes.size(); ++i) {
        while (!pq.empty() && visited[pq.top().second]) {
            pq.pop();
        }
        if (pq.empty()) {
            cout << "Impossible" << endl;
            return 0;
        }
        int node = pq.top().second;
        pq.pop();
        min_cost += a[node];
        visited[node] = true;
    }
    
    cout << min_cost << endl;
    return 0;
}
