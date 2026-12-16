#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPrepareDinner(int N, int K, vector<int>& S, vector<vector<int>>& B) {
    // Convert the problem into a maximum flow problem
    // Source node: 0, Sink node: N+1
    const int SOURCE = 0;
    const int SINK = N + 1;
    const int NODES = N + K + 2;
    vector<vector<int>> capacity(NODES, vector<int>(NODES, 0));
    
    // Connect source to each blood type
    for (int i = 0; i < K; ++i) {
        capacity[SOURCE][i + 1] = S[i];
    }
    
    // Connect each blood type to each vampire
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < K; ++j) {
            capacity[j + 1][N + j + 1] = B[i][j];
        }
    }
    
    // Connect each vampire to the sink
    for (int i = 0; i < N; ++i) {
        int sum = 0;
        for (int j = 0; j < K; ++j) {
            sum += B[i][j];
        }
        capacity[N + i + 1][SINK] = sum;
    }
    
    // Ford-Fulkerson algorithm to find the maximum flow
    auto bfs = [&](vector<int>& parent) -> bool {
        fill(parent.begin(), parent.end(), -1);
        queue<int> q;
        q.push(SOURCE);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v = 0; v < NODES; ++v) {
                if (parent[v] == -1 && capacity[u][v] > 0) {
                    parent[v] = u;
                    q.push(v);
                    if (v == SINK) return true;
                }
            }
        }
        return false;
    };
    
    vector<int> parent(NODES, -1);
    int maxFlow = 0;
    while (bfs(parent)) {
        int pathFlow = INT_MAX;
        for (int v = SINK; v != SOURCE; v = parent[v]) {
            int u = parent[v];
            pathFlow = min(pathFlow, capacity[u][v]);
        }
        for (int v = SINK; v != SOURCE; v = parent[v]) {
            int u = parent[v];
            capacity[u][v] -= pathFlow;
            capacity[v][u] += pathFlow;
        }
        maxFlow += pathFlow;
    }
    
    // Check if the total flow is equal to the sum of all required blood amounts
    int totalRequired = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < K; ++j) {
            totalRequired += B[i][j];
        }
    }
    
    return maxFlow == totalRequired;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, K;
    while (cin >> N >> K) {
        if (N == 0 && K == 0) break;
        
        vector<int> S(K);
        for (int i = 0; i < K; ++i) {
            cin >> S[i];
        }
        
        vector<vector<int>> B(N, vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                cin >> B[i][j];
            }
        }
        
        if (canPrepareDinner(N, K, S, B)) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }
    
    return 0;
}
