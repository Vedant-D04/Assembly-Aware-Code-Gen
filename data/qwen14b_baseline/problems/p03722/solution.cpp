#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

typedef long long ll;

struct Edge {
    int to;
    ll weight;
};

int main() {
    int N, M;
    cin >> N >> M;

    vector<vector<Edge>> graph(N + 1);
    for (int i = 0; i < M; ++i) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        graph[a].push_back({b, c});
    }

    vector<ll> dist(N + 1, LLONG_MIN);
    dist[1] = 0;

    queue<int> q;
    q.push(1);

    bool has_cycle = false;
    vector<bool> in_queue(N + 1, false);
    in_queue[1] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        in_queue[u] = false;

        for (const auto& edge : graph[u]) {
            int v = edge.to;
            ll weight = edge.weight;

            if (dist[v] < dist[u] + weight) {
                dist[v] = dist[u] + weight;
                q.push(v);
                in_queue[v] = true;

                // Check for cycle
                if (in_queue[v] && v == N) {
                    has_cycle = true;
                }
            }
        }
    }

    if (has_cycle) {
        cout << "inf" << endl;
    } else {
        cout << dist[N] << endl;
    }

    return 0;
}
