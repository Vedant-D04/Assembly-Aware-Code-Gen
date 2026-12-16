#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int, int> pi;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define trav(x, v) for(auto &x : v)
#define sz(x) (int)(x).size()
#define subnb true
#define Lnb true
#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define ff first
#define ss second
#define nul numeric_limits<int>::min()

const int INF = 1e9 + 7;
const int MOD = 1e9 + 7;
const ll LLINF = 4e18;

int N, M;
vector<vector<int>> adj;
set<int> current, visited, all;

bool cycle() {
    bool ret = false;
    if(visited == all) return true;
    vector<int> next;
    for(auto v : current){
        for(auto u : adj[v]){
            if(!visited.count(u)){
                visited.insert(u);
                next.push_back(u);
            }
        }
    }
    if(next == current) ret = true;
    current = next;
    return ret;
}

int main(){
    fastio;
    cin >> N >> M;
    adj.resize(N+1);
    rep(i, 1, N) all.insert(i);
    rep(i, 1, M){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    current.insert(1);
    visited.insert(1);
    int cnt = 0;
    while(1){
        if(cycle()) break;
        cnt++;
    }
    if(cnt == N) cout << "-1";
    else cout << cnt;
}
