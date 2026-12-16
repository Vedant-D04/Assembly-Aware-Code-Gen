#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    int n, q;
    cin >> n >> q;

    // Adjacency list representation of the tree
    vector<int> ki[n];
    int a, b;
    for(int i = 0; i < n-1; ++i) {
        cin >> a >> b;
        a--, b--;
        ki[a].push_back(b);
        ki[b].push_back(a);
    }

    // Counter increments for each vertex
    int cnt[n] = {0};

    // Process each update operation
    for(int i = 0; i < q; ++i) {
        cin >> a >> b;
        cnt[a-1] += b;
    }

    // BFS to propagate updates from root to all nodes
    queue<int> que;
    bool visited[n] = {false};
    que.push(0);
    visited[0] = true;

    while(!que.empty()) {
        int v = que.front();
        que.pop();
        for(int nv : ki[v]) {
            if(visited[nv]) continue;
            visited[nv] = true;
            cnt[nv] += cnt[v];
            que.push(nv);
        }
    }

    // Output the final counter values
    for(int i = 0; i < n; ++i) {
        cout << cnt[i] << (i < n-1 ? ' ' : '\n');
    }

    return 0;
}
