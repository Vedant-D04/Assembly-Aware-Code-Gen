#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    int N, m;
    cin >> N >> m;

    vector<vector<int>> adj(N + 1);
    vector<int> indegree(N + 1, 0);

    for (int i = 0; i < m; ++i) {
        int c, d;
        cin >> c >> d;
        adj[d].push_back(c);
        indegree[c]++;
    }

    queue<int> q;
    for (int i = 1; i <= N; ++i) {
        if (indegree[i] == 0) {
            q.push(i);
        }
    }

    vector<int> order;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            indegree[v]--;
            if (indegree[v] == 0) {
                q.push(v);
            }
        }
    }

    if (order.size() != N) {
        cout << -1 << endl;
        return 0;
    }

    int total_distance = 0;
    for (int i = 0; i < N; ++i) {
        total_distance += abs(order[i] - (i + 1));
    }
    total_distance += N + 1; // Distance from last shop to exit

    cout << total_distance << endl;

    return 0;
}
