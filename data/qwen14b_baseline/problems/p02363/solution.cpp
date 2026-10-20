#include <iostream>
#include <vector>
#include <climits>

using namespace std;

const int INF = INT_MAX / 2;

void floydWarshall(int V, vector<vector<int>>& graph) {
    for (int k = 0; k < V; ++k) {
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) {
                if (graph[i][k] != INF && graph[k][j] != INF && graph[i][j] > graph[i][k] + graph[k][j]) {
                    graph[i][j] = graph[i][k] + graph[k][j];
                }
            }
        }
    }

    // Check for negative cycles
    for (int i = 0; i < V; ++i) {
        if (graph[i][i] < 0) {
            cout << "NEGATIVE CYCLE" << endl;
            return;
        }
    }

    // Print the shortest path matrix
    for (int i = 0; i < V; ++i) {
        for (int j = 0; j < V; ++j) {
            if (graph[i][j] == INF) {
                cout << "INF";
            } else {
                cout << graph[i][j];
            }
            if (j < V - 1) {
                cout << " ";
            }
        }
        cout << endl;
    }
}

int main() {
    int V, E;
    cin >> V >> E;

    vector<vector<int>> graph(V, vector<int>(V, INF));

    for (int i = 0; i < E; ++i) {
        int s, t, d;
        cin >> s >> t >> d;
        graph[s][t] = d;
    }

    for (int i = 0; i < V; ++i) {
        graph[i][i] = 0;
    }

    floydWarshall(V, graph);

    return 0;
}
