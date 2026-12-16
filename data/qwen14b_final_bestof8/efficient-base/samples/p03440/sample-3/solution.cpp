#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, rank;
    DSU(int n) : parent(n), rank(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int u) {
        return parent[u] == u ? u : (parent[u] = find(parent[u]));
    }
    bool merge(int u, int v) {
        u = find(u), v = find(v);
        if (u == v) return false;
        if (rank[u] > rank[v]) swap(u, v);
        parent[u] = v;
        if (rank[u] == rank[v]) rank[v]++;
        return true;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> values(N);
    for(auto &v : values) cin >> v;

    DSU dsu(N);
    for(int i=0;i<M;++i){
        int u, v;
        cin >> u >> v;
        dsu.merge(u, v);
    }

    int components = 0;
    long long cost = 0;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;

    for(int i=0;i<N;++i){
        if(dsu.find(i) == i){
            ++components;
            pq.push({values[i], i});
        }
    }

    if(components == 1){
        cout << "0\n";
        return 0;
    }else if(components > N - M){
        cout << "Impossible\n";
        return 0;
    }

    while(components > 1){
        auto [val, node] = pq.top();
        pq.pop();
        if(dsu.merge(node, pq.top().second)){
            cost += val + pq.top().first;
            pq.pop();
            --components;
        }
    }

    cout << cost << "\n";

    return 0;
}
