#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<bool> visited(n, false);
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].first >> edges[i].second;
        --edges[i].first;
        --edges[i].second;
        visited[edges[i].first] = true;
        visited[edges[i].second] = true;
    }

    priority_queue<int, vector<int>, greater<int>> pq;
    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            pq.push(a[i]);
        }
    }

    if (pq.size() > m + 1) {
        cout << "Impossible\n";
        return 0;
    }

    long long cost = 0;
    while (pq.size() > 1) {
        int u = pq.top(); pq.pop();
        int v = pq.top(); pq.pop();
        cost += u + v;
        pq.push(u + v);
    }

    cout << cost << '\n';
    return 0;
}
