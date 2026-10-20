#include <iostream>
#include <vector>
#include <list>
#include <algorithm>

using namespace std;

class Graph {
    int V; // Number of vertices
    vector<list<int>> adj; // Adjacency list
    vector<int> d; // Discovery times
    vector<int> f; // Finish times
    int time; // Global time counter

public:
    Graph(int V) : V(V), adj(V + 1), d(V + 1, 0), f(V + 1, 0), time(0) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }

    void DFSUtil(int v, vector<bool>& visited) {
        visited[v] = true;
        d[v] = ++time;

        for (auto i = adj[v].begin(); i != adj[v].end(); ++i) {
            if (!visited[*i]) {
                DFSUtil(*i, visited);
            }
        }

        f[v] = ++time;
    }

    void DFS() {
        vector<bool> visited(V + 1, false);

        for (int i = 1; i <= V; i++) {
            if (!visited[i]) {
                DFSUtil(i, visited);
            }
        }

        for (int i = 1; i <= V; i++) {
            cout << i << " " << d[i] << " " << f[i] << endl;
        }
    }
};

int main() {
    int n;
    cin >> n;

    Graph g(n);

    for (int i = 1; i <= n; i++) {
        int u, k;
        cin >> u >> k;
        for (int j = 0; j < k; j++) {
            int v;
            cin >> v;
            g.addEdge(u, v);
        }
    }

    g.DFS();

    return 0;
}
