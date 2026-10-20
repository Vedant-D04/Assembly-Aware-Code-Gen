#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

class Graph {
    int V;
    vector<vector<int>> adjList;
public:
    Graph(int V) : V(V), adjList(V) {}

    void addEdge(int u, int v) {
        adjList[u].push_back(v);
    }

    bool dfs(int node, vector<bool>& visited, vector<bool>& recStack) {
        if (!visited[node]) {
            visited[node] = true;
            recStack[node] = true;

            for (int neighbor : adjList[node]) {
                if (!visited[neighbor] && dfs(neighbor, visited, recStack)) {
                    return true;
                } else if (recStack[neighbor]) {
                    return true;
                }
            }
        }
        recStack[node] = false;
        return false;
    }

    bool hasCycle() {
        vector<bool> visited(V, false);
        vector<bool> recStack(V, false);

        for (int i = 0; i < V; ++i) {
            if (dfs(i, visited, recStack)) {
                return true;
            }
        }
        return false;
    }
};

int main() {
    int V, E;
    cin >> V >> E;

    Graph g(V);
    for (int i = 0; i < E; ++i) {
        int s, t;
        cin >> s >> t;
        g.addEdge(s, t);
    }

    if (g.hasCycle()) {
        cout << 1 << endl;
    } else {
        cout << 0 << endl;
    }

    return 0;
}
