#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> rank(N + 1, 0);
    vector<int> parent(N + 1, 0);
    vector<int> diff(N + 1, 0);

    for(int i = 1; i <= N; ++i){
        parent[i] = i;
    }

    auto find = [&](int u) -> int {
        if(parent[u] != u){
            int root = find(parent[u]);
            diff[u] += diff[parent[u]];
            parent[u] = root;
        }
        return parent[u];
    };

    auto unite = [&](int u, int v, int d) -> bool {
        int rootu = find(u);
        int rootv = find(v);
        if(rootu == rootv){
            return diff[v] - diff[u] == d;
        }
        if(rank[rootu] > rank[rootv]){
            parent[rootv] = rootu;
            diff[rootv] = diff[u] - diff[v] + d;
        } else {
            parent[rootu] = rootv;
            diff[rootu] = diff[v] - diff[u] - d;
            if(rank[rootu] == rank[rootv]){
                ++rank[rootv];
            }
        }
        return true;
    };

    bool consistent = true;
    for(int i = 0; i < M; ++i){
        int L, R, D;
        cin >> L >> R >> D;
        if(!unite(L, R, D)){
            consistent = false;
            break;
        }
    }

    cout << (consistent ? "Yes\n" : "No\n");

    return 0;
}
