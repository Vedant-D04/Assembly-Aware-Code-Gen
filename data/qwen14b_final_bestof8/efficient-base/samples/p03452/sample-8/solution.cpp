#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> parent(N + 1);
    vector<int> rank(N + 1, 0);
    vector<int> diff(N + 1, 0);

    for(int i = 1; i <= N; ++i){
        parent[i] = i;
    }

    function<int(int)> find = [&](int u){
        if(parent[u] == u){
            return u;
        }
        int root = find(parent[u]);
        diff[u] += diff[parent[u]];
        return parent[u] = root;
    };

    function<void(int, int, int)> merge = [&](int u, int v, int d){
        int rootU = find(u);
        int rootV = find(v);
        if(rootU != rootV){
            if(rank[rootU] > rank[rootV]){
                parent[rootV] = rootU;
                diff[rootV] = d + diff[u] - diff[v];
            }else{
                parent[rootU] = rootV;
                diff[rootU] = -d + diff[v] - diff[u];
                if(rank[rootU] == rank[rootV]){
                    ++rank[rootV];
                }
            }
        }else if(d + diff[u] != diff[v]){
            cout << "No\n";
            return;
        }
    };

    for(int i = 0; i < M; ++i){
        int L, R, D;
        cin >> L >> R >> D;
        merge(L, R, D);
    }

    cout << "Yes\n";
    return 0;
}
