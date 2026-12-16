#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

const int MOD = 1000000007;

// Function to find the root of the component containing x
int find(vector<int>& parent, int x) {
    return parent[x] < 0 ? x : parent[x] = find(parent, parent[x]);
}

// Function to union the components containing x and y
void unite(vector<int>& parent, int x, int y) {
    x = find(parent, x);
    y = find(parent, y);
    if (x == y) return;
    if (parent[x] > parent[y]) swap(x, y);
    parent[x] += parent[y];
    parent[y] = x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    while (cin >> N >> M && N != 0 && M != 0) {
        vector<int> parent(N + 1, -1);
        vector<unordered_set<int>> adj(N + 1);

        // Build the graph
        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            adj[a].insert(b);
            adj[b].insert(a);
        }

        // Perform DFS to find all connected components
        vector<bool> visited(N + 1, false);
        int components = 0;

        for (int i = 1; i <= N; ++i) {
            if (!visited[i]) {
                components++;
                vector<int> stack{i};
                visited[i] = true;

                while (!stack.empty()) {
                    int v = stack.back();
                    stack.pop_back();

                    for (int u : adj[v]) {
                        if (!visited[u]) {
                            visited[u] = true;
                            stack.push_back(u);
                        }
                    }
                }
            }
        }

        // Calculate the number of essentially different characters
        long long result = 1;
        for (int i = 0; i < components; ++i) {
            result = (result * 2) % MOD;
        }

        cout << result << '\n';
    }

    return 0;
}
