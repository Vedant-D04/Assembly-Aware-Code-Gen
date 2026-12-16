#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int find(int x, vector<int> &parent) {
    if (parent[x] != x) parent[x] = find(parent[x], parent);
    return parent[x];
}

void unite(int x, int y, vector<int> &parent) {
    int rootX = find(x, parent);
    int rootY = find(y, parent);
    if (rootX != rootY) {
        parent[rootX] = rootY;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    while(true) {
        int N, M;
        cin >> N >> M;
        
        if(N == 0 && M == 0) break;
        
        vector<int> parent(N+1);
        for(int i=1; i<=N; i++) parent[i] = i;
        
        for(int i=0; i<M; i++) {
            int a, b;
            cin >> a >> b;
            unite(a, b, parent);
        }
        
        unordered_map<int, int> count;
        for(int i=1; i<=N; i++) {
            count[find(i, parent)]++;
        }
        
        long long result = 1;
        for(auto &p : count) {
            result = (result * (1LL << p.second)) % MOD;
        }
        
        cout << result << '\n';
    }
}
