#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200000;
const int INF = 1e9;

int N, M;
vector<int> adj[MAXN];
int vis[MAXN];

inline void add_edge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

inline bool bfs(int src) {
    queue<int> q;
    q.push(src);
    vis[src] = 1;
    int cnt = 0;
    while (!q.empty()) {
        int sz = q.size();
        cnt++;
        for (int i = 0; i < sz; i++) {
            int u = q.front(); q.pop();
            for (auto v : adj[u]) {
                if (!vis[v]) {
                    vis[v] = 1;
                    q.push(v);
                }
            }
        }
    }
    return cnt <= 2;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin >> N >> M;
    for(int i = 0; i < M; i++){
        int u, v;
        cin >> u >> v;
        add_edge(u-1, v-1);
    }
    
    memset(vis, 0, sizeof(vis));
    if(bfs(0)){
        cout << 0 << '\n';
    } else {
        cout << -1 << '\n';
    }
    return 0;
}
