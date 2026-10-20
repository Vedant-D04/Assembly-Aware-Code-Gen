#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 2500;
const int MAXM = 5000;
const ll INF = 1e18;

struct Edge {
    int to, cost;
};

vector<Edge> adj[MAXN];
int N, M, P;
ll dist[MAXN];

void dijkstra(int src) {
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    fill(dist, dist + N, INF);
    dist[src] = 0;
    pq.push({0, src});
    
    while (!pq.empty()) {
        ll d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        
        if (d > dist[u]) continue;
        
        for (const auto &e : adj[u]) {
            int v = e.to;
            int c = e.cost;
            if (dist[u] + c < dist[v]) {
                dist[v] = dist[u] + c;
                pq.push({dist[v], v});
            }
        }
    }
}

bool has_cycle(int u, vector<int> &vis, vector<int> &rec_stack) {
    if (rec_stack[u]) return true;
    if (vis[u]) return false;
    
    vis[u] = 1;
    rec_stack[u] = 1;
    
    for (const auto &e : adj[u]) {
        if (has_cycle(e.to, vis, rec_stack)) return true;
    }
    
    rec_stack[u] = 0;
    return false;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin >> N >> M >> P;
    
    for(int i=0;i<M;i++){
        int A, B, C;
        cin >> A >> B >> C;
        A--; B--;
        adj[A].push_back({B, C});
    }
    
    // Check for cycles
    vector<int> vis(N, 0), rec_stack(N, 0);
    bool cycle = false;
    for(int i=0;i<N;i++){
        if(!vis[i]){
            if(has_cycle(i, vis, rec_stack)){
                cycle = true;
                break;
            }
        }
    }
    
    if(cycle){
        cout << "-1\n";
        return 0;
    }
    
    // Dijkstra's algorithm to find shortest path to N
    dijkstra(0);
    
    ll max_score = -1;
    for(int i=0;i<N;i++){
        ll time = dist[i];
        ll coins = dist[i];
        ll payment = time * P;
        ll score = coins - payment;
        if(score > max_score){
            max_score = score;
        }
    }
    
    cout << max_score << "\n";
    return 0;
}
