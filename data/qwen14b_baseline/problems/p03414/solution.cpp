#include <bits/stdc++.h>
using namespace std;

struct SCC {
    vector<vector<int>> adj, radj;
    vector<int> order, comp;
    vector<bool> visited;
    int n, m, cnt;

    SCC(int _n) : n(_n), m(0), cnt(0), adj(n), radj(n), visited(n) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        radj[v].push_back(u);
        ++m;
    }

    void dfs1(int u) {
        visited[u] = true;
        for (int v : adj[u]) {
            if (!visited[v]) dfs1(v);
        }
        order.push_back(u);
    }

    void dfs2(int u) {
        visited[u] = true;
        comp[u] = cnt;
        for (int v : radj[u]) {
            if (!visited[v]) dfs2(v);
        }
    }

    vector<int> get_scc() {
        fill(visited.begin(), visited.end(), false);
        order.clear();
        for (int i = 0; i < n; ++i) {
            if (!visited[i]) dfs1(i);
        }
        fill(visited.begin(), visited.end(), false);
        comp.resize(n);
        vector<int> scc_sizes;
        reverse(order.begin(), order.end());
        for (int u : order) {
            if (!visited[u]) {
                dfs2(u);
                ++cnt;
                scc_sizes.push_back(0);
            }
        }
        for (int i = 0; i < n; ++i) {
            ++scc_sizes[comp[i]];
        }
        return scc_sizes;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    SCC scc(N);
    vector<pair<int, int>> edges(M);
    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b;
        edges[i] = {a, b};
        scc.add_edge(a, b);
    }

    auto scc_sizes = scc.get_scc();

    for (int i = 0; i < M; ++i) {
        int a = edges[i].first;
        int b = edges[i].second;
        if (comp[a] == comp[b]) {
            cout << "same\n";
        } else {
            // Temporarily remove the edge
            scc.adj[a].erase(find(scc.adj[a].begin(), scc.adj[a].end(), b));
            scc.radj[b].erase(find(scc.radj[b].begin(), scc.radj[b].end(), a));

            // Add the reversed edge
            scc.add_edge(b, a);

            // Recalculate SCCs
            fill(scc.visited.begin(), scc.visited.end(), false);
            scc.cnt = 0;
            scc.comp.clear();
            scc.get_scc();

            if (scc_sizes.size() != scc.cnt) {
                cout << "diff\n";
            } else {
                bool same = true;
                for (int j = 0; j < N; ++j) {
                    if (scc.comp[j] != comp[j]) {
                        same = false;
                        break;
                    }
                }
                cout << (same ? "same" : "diff") << "\n";
            }

            // Restore the original graph
            scc.adj[a].push_back(b);
            scc.radj[b].push_back(a);
        }
    }

    return 0;
}
