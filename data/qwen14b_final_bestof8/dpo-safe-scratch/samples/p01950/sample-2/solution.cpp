#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
vector<int> adj[MAXN];
bool visited[MAXN];
int N, M;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> N >> M;
    for(int i=0;i<M;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> current={1};
    visited[1] = true;
    int loop_count = 0;
    unordered_set<vector<int>,hash<vector<int>>,equal_to<vector<int>>> seen;
    seen.insert(current);
    while(true){
        vector<int> found;
        for(auto v:current){
            for(auto u:adj[v]){
                if(!visited[u]){
                    visited[u] = true;
                    found.push_back(u);
                }
            }
        }
        if(found.empty()){
            cout << "-1\n";
            return 0;
        }
        sort(found.begin(),found.end());
        if(seen.find(found)!=seen.end()){
            break;
        }
        seen.insert(found);
        current = found;
        loop_count++;
    }
    cout << loop_count << "\n";
}
