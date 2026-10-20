#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int INF = 1e9;

struct Edge {
    int to, capacity, flow, rev;
};

class MaxFlow {
public:
    vector<vector<Edge>> graph;
    vector<int> level, work;
    int n;

    MaxFlow(int n) : n(n), graph(n), level(n), work(n) {}

    void addEdge(int from, int to, int capacity) {
        graph[from].push_back({to, capacity, 0, (int)graph[to].size()});
        graph[to].push_back({from, 0, 0, (int)graph[from].size() - 1});
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (const auto& e : graph[v]) {
                if (e.capacity > e.flow && level[e.to] == -1) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] != -1;
    }

    int dfs(int v, int t, int f) {
        if (v == t) return f;
        for (int& i = work[v]; i < graph[v].size(); ++i) {
            Edge& e = graph[v][i];
            if (level[e.to] > level[v] && e.capacity > e.flow) {
                int d = dfs(e.to, t, min(f, e.capacity - e.flow));
                if (d > 0) {
                    e.flow += d;
                    graph[e.to][e.rev].flow -= d;
                    return d;
                }
            }
        }
        return 0;
    }

    int maxFlow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            fill(work.begin(), work.end(), 0);
            while (int f = dfs(s, t, INF)) {
                flow += f;
            }
        }
        return flow;
    }
};

int main() {
    int n, m;
    cin >> n >> m;
    MaxFlow mf(n + 2);
    int s = n, t = n + 1;

    for (int i = 0; i < m; ++i) {
        int u, v, f;
        cin >> u >> v >> f;
        mf.addEdge(u - 1, v - 1, f);
        mf.addEdge(v - 1, u - 1, f);
    }

    for (int i = 0; i < n; ++i) {
        mf.addEdge(s, i, INF);
        mf.addEdge(i, t, INF);
    }

    cout << mf.maxFlow(s, t) << endl;
    return 0;
}
