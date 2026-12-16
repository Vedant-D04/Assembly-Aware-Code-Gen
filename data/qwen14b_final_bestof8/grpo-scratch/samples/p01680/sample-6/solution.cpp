#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

vector<int> adj[100001], radj[100001];
stack<int> st;
int disc[100001], low[100001];
bool onstack[100001];
int scc_id[100001];
vector<vector<int>> sccs;
int dfs_clock = 0, scc_cnt = 0;

void tarjan(int u) {
    disc[u] = low[u] = ++dfs_clock;
    onstack[u] = true;
    st.push(u);
    for (int v : adj[u]) {
        if (!disc[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (onstack[v]) {
            low[u] = min(low[u], disc[v]);
        }
    }
    if (low[u] == disc[u]) {
        vector<int> scc;
        while (true) {
            int v = st.top(); st.pop();
            onstack[v] = false;
            scc.push_back(v);
            if (v == u) break;
        }
        sccs.push_back(scc);
        for (int v : scc) {
            scc_id[v] = scc_cnt;
        }
        ++scc_cnt;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, M;
    while (cin >> N >> M && (N || M)) {
        // Clear previous data
        for (int i = 1; i <= N; ++i) {
            adj[i].clear();
            radj[i].clear();
            disc[i] = low[i] = 0;
            onstack[i] = false;
            scc_id[i] = 0;
        }
        sccs.clear();
        dfs_clock = 0;
        scc_cnt = 0;
        
        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            radj[b].push_back(a);
        }
        
        // Perform Tarjan's algorithm to find SCCs
        for (int i = 1; i <= N; ++i) {
            if (!disc[i]) {
                tarjan(i);
            }
        }
        
        // Count the number of essentially different characters
        long long result = 1;
        for (const auto& scc : sccs) {
            int scc_size = scc.size();
            // Number of ways to assign states to attributes in the SCC
            // such that no two attributes have light states
            result = (result * (1LL << scc_size)) % MOD;
        }
        
        cout << result << '\n';
    }
    
    return 0;
}
