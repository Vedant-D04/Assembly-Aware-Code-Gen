#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
vector<int> adj[MAXN];
bool visited[MAXN];
int N, M;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;
    for(int i=0;i<M;++i){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    queue<int> q;
    q.push(1);
    visited[1] = true;

    int iterations = 0;
    while(!q.empty()){
        int sz = q.size();
        bool all_visited = true;
        unordered_set<int> found;

        for(int i=0;i<sz;++i){
            int v = q.front(); q.pop();
            for(auto &u : adj[v]){
                if(!visited[u]){
                    found.insert(u);
                    visited[u] = true;
                }
            }
        }

        if(found.size() == 0){
            break;
        }

        for(auto &u : found){
            q.push(u);
        }

        iterations++;
        for(int i=2;i<=N;++i){
            if(!visited[i]){
                all_visited = false;
                break;
            }
        }

        if(all_visited){
            cout << iterations << "\n";
            return 0;
        }
    }

    cout << "-1\n";
    return 0;
}
