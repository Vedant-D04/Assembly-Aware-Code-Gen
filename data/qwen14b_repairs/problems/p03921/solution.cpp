#include <functional>
#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    vector<unordered_set<int>> languages(N);
    for(int i = 0; i < N; ++i){
        int K;
        cin >> K;
        for(int j = 0; j < K; ++j){
            int lang;
            cin >> lang;
            languages[i].insert(lang);
        }
    }
    
    // Union-Find data structure to manage connected components
    vector<int> parent(N);
    iota(parent.begin(), parent.end(), 0);
    
    std::function<int(int)> find = [&](int x) -> int {
        if(parent[x] != x){
            parent[x] = find(parent[x]);
        }
        return parent[x];
    };
    
    auto unite = [&](int x, int y) -> void {
        int rootX = find(x);
        int rootY = find(y);
        if(rootX != rootY){
            parent[rootX] = rootY;
        }
    };
    
    // Check direct communication
    for(int i = 0; i < N; ++i){
        for(int j = i + 1; j < N; ++j){
            if(!languages[i].empty() && !languages[j].empty()){
                bool canCommunicate = false;
                for(int lang : languages[i]){
                    if(languages[j].count(lang)){
                        canCommunicate = true;
                        break;
                    }
                }
                if(canCommunicate){
                    unite(i, j);
                }
            }
        }
    }
    
    // Check indirect communication
    vector<bool> visited(N, false);
    function<void(int)> dfs = [&](int node) -> void {
        visited[node] = true;
        for(int i = 0; i < N; ++i){
            if(!visited[i] && find(i) == find(node)){
                dfs(i);
            }
        }
    };
    
    dfs(0);
    
    // If all nodes are visited, it means all participants can communicate
    if(all_of(visited.begin(), visited.end(), [](bool v){ return v; })){
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }
    
    return 0;
}
