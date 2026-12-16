#include <cstdio>
#include <vector>
#include <stack>

const int MOD = 1000000007;

using namespace std;

// Function to perform DFS and mark visited nodes
void dfs(int node, const vector<vector<int>> &graph, vector<bool> &visited) {
    stack<int> s;
    s.push(node);
    while (!s.empty()) {
        int u = s.top();
        s.pop();
        if (!visited[u]) {
            visited[u] = true;
            for (int v : graph[u]) {
                if (!visited[v]) {
                    s.push(v);
                }
            }
        }
    }
}

int main() {
    int N, M;
    while (true) {
        scanf("%d %d", &N, &M);
        if (N == 0 && M == 0) break;
        
        vector<vector<int>> graph(N + 1);
        for (int i = 0; i < M; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            graph[a].push_back(b);
            graph[b].push_back(a);
        }
        
        vector<bool> visited(N + 1, false);
        int components = 0;
        
        // Find all connected components
        for (int i = 1; i <= N; ++i) {
            if (!visited[i]) {
                dfs(i, graph, visited);
                components++;
            }
        }
        
        // Calculate the number of essentially different characters
        long long result = 1;
        for (int i = 0; i < components; ++i) {
            result = (result * 2) % MOD;
        }
        
        printf("%lld\n", result);
    }
    
    return 0;
}
