#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<vector<int>> adj(N + 1);
    for(int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    unordered_set<int> current = {1};
    unordered_set<int> visited = {1};
    int iterations = 0;

    while(true) {
        unordered_set<int> found;
        for(int v : current) {
            for(int u : adj[v]) {
                if(visited.find(u) == visited.end()) {
                    found.insert(u);
                }
            }
        }

        if(found.empty()) break;

        iterations++;
        if(found.size() == N - visited.size()) {
            cout << -1 << endl;
            return 0;
        }

        current = move(found);
        visited.insert(current.begin(), current.end());
    }

    cout << iterations << endl;
    return 0;
}
