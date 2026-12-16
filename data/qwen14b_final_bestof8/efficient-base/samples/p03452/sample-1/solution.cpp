#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> parent(N+1);
    vector<ll> rank(N+1, 0);
    vector<ll> diff(N+1, 0);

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

    auto unite = [&](int u, int v, ll d) -> bool {
        int rootu = find(u);
        int rootv = find(v);

        if(rootu == rootv){
            return diff[v] - diff[u] == d;
        }

        if(rank[rootu] > rank[rootv]){
            parent[rootv] = rootu;
            diff[rootv] = diff[u] + d - diff[v];
        } else {
            parent[rootu] = rootv;
            diff[rootu] = diff[v] - d - diff[u];
            if(rank[rootu] == rank[rootv]) rank[rootv]++;
        }
        return true;
    };

    bool possible = true;
    for(int i = 0; i < M; ++i){
        int L, R, D;
        cin >> L >> R >> D;
        if(!unite(L, R, D)){
            possible = false;
            break;
        }
    }

    cout << (possible ? "Yes\n" : "No\n");

    return 0;
}
