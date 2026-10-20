#include <iostream>
#include <vector>
#include <stack>

int main() {
    int V, E;
    std::cin >> V >> E;

    std::vector<std::vector<int>> adj(V);
    for(int i = 0; i < E; ++i) {
        int s, t;
        std::cin >> s >> t;
        adj[s].push_back(t);
    }

    std::vector<bool> visited(V, false);
    std::vector<bool> recStack(V, false);

    auto dfs = [&](auto&& self, int v) -> bool {
        if(recStack[v]) return true;
        if(visited[v]) return false;

        visited[v] = true;
        recStack[v] = true;

        for(auto u : adj[v]) {
            if(self(self, u)) return true;
        }

        recStack[v] = false;
        return false;
    };

    for(int i = 0; i < V; ++i) {
        if(dfs(dfs, i)) {
            std::cout << 1 << '\n';
            return 0;
        }
    }

    std::cout << 0 << '\n';
}
