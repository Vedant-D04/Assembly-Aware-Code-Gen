#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    vector<int> parent(n + 1);
    vector<int> rank(n + 1, 1);
    iota(parent.begin(), parent.end(), 0);

    function<int(int)> find = [&](int u){
        return parent[u] == u ? u : parent[u] = find(parent[u]);
    };

    for(int i=0;i<m;++i){
        int l, r, d;
        cin >> l >> r >> d;
        int rootl = find(l), rootr = find(r);
        if(rootl == rootr){
            if(d != (parent[l] - parent[r])){
                cout << "No";
                return 0;
            }
        }else{
            if(rank[rootl] > rank[rootr]){
                parent[rootr] = parent[l];
                parent[r] = parent[r] - parent[l] + d;
            }else{
                parent[rootl] = parent[r];
                parent[l] = parent[l] - parent[r] - d;
                if(rank[rootl] == rank[rootr]) ++rank[rootr];
            }
        }
    }
    cout << "Yes";
}
