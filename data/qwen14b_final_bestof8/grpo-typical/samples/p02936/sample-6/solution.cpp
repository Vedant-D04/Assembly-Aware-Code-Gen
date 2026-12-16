#include <iostream>
#include <vector>
using namespace std;

const int MAX_N = 200005;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> adj[MAX_N];
    int a, b;
    for (int i = 0; i < n - 1; ++i) {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int p, x;
    int cnt[MAX_N] = {0};
    for (int i = 0; i < q; ++i) {
        cin >> p >> x;
        cnt[p]++;
    }

    int dist[MAX_N];
    bool visited[MAX_N];
    fill(dist, dist + n + 1, -1);
    fill(visited, visited + n + 1, false);

    int que[MAX_N];
    int front = 0, back = 0;
    que[back++] = 1;
    dist[1] = 0;
    visited[1] = true;

    while (front < back) {
        int v = que[front++];
        for (int nv : adj[v]) {
            if (!visited[nv]) {
                visited[nv] = true;
                dist[nv] = dist[v] + 1;
                cnt[nv] += cnt[v];
                que[back++] = nv;
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << cnt[i] << ' ';
    }
    cout << '\n';

    return 0;
}
