#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>

using namespace std;

const int MAX_N = 100000;
const int MAX_M = 100000;

int adj[MAX_N][MAX_N];
bool visited[MAX_N * 2];

int BFS(int n, int source) {
    queue<int> q;
    q.push(source);
    visited[source] = true;
    int level = 0;
    unordered_set<int> current;
    unordered_set<int> next;

    current.insert(source);

    while (!q.empty()) {
        int size = q.size();
        for (int i = 0; i < size; ++i) {
            int v = q.front();
            q.pop();
            for (int u = 0; u < n; ++u) {
                if (adj[v][u] && !visited[u]) {
                    visited[u] = true;
                    next.insert(u);
                    q.push(u);
                }
            }
        }
        if (next.empty()) {
            break;
        }
        current.clear();
        current.swap(next);
        ++level;
    }

    return level;
}

int main() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        adj[a][b] = adj[b][a] = 1;
    }

    int ans = BFS(n, 0);

    if (ans == -1) {
        cout << -1 << '\n';
    } else {
        cout << ans << '\n';
    }

    return 0;
}
