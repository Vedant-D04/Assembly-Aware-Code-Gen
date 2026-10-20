#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

const int INF = INT_MAX;

struct Edge {
    int to, weight;
};

void dijkstra(const vector<vector<Edge>>& graph, int start, vector<int>& dist) {
    int n = graph.size();
    dist.assign(n, INF);
    dist[start] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.emplace(0, start);

    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (d > dist[u]) continue;

        for (const auto& e : graph[u]) {
            int v = e.to;
            int w = e.weight;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.emplace(dist[v], v);
            }
        }
    }
}

int main() {
    int N, M;
    cin >> N >> M;

    vector<vector<Edge>> graph(N);
    for (int i = 0; i < M; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        --a; --b;
        graph[a].push_back(Edge{b, c});
        graph[b].push_back(Edge{a, c});
    }

    vector<int> count(M, 0);

    for (int i = 0; i < N; ++i) {
        vector<int> dist;
        dijkstra(graph, i, dist);
        for (int j = 0; j < M; ++j) {
            int a, b, c;
            cin >> a >> b >> c;
            --a; --b;
            if (dist[a] + c == dist[b]) {
                count[j]++;
            }
        }
    }

    int result = 0;
    for (int i = 0; i < M; ++i) {
        if (count[i] == N - 1) {
            result++;
        }
    }

    cout << result << endl;

    return 0;
}
