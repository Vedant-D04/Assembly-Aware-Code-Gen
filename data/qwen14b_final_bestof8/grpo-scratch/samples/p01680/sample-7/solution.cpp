#include <iostream>
#include <vector>
#include <stack>

using namespace std;

const int MOD = 1000000007;

// Function to perform DFS and count the size of each connected component
void dfs(int u, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& component_sizes) {
    stack<int> s;
    s.push(u);
    visited[u] = true;
    while (!s.empty()) {
        int v = s.top();
        s.pop();
        for (int w : adj[v]) {
            if (!visited[w]) {
                visited[w] = true;
                s.push(w);
            }
        }
    }
    component_sizes.push_back(1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    while (cin >> N >> M) {
        if (N == 0 && M == 0) break;

        vector<vector<int>> adj(N + 1);
        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        vector<bool> visited(N + 1, false);
        vector<int> component_sizes;
        for (int i = 1; i <= N; ++i) {
            if (!visited[i]) {
                dfs(i, adj, visited, component_sizes);
            }
        }

        long long result = 0;
        for (int size : component_sizes) {
            long long component_result = 1;
            for (int j = 0; j < size; ++j) {
                component_result = (component_result * 2) % MOD;
            }
            component_result = (component_result - 1 + MOD) % MOD;
            result = (result + component_result) % MOD;
        }

        cout << result << '\n';
    }

    return 0;
}
