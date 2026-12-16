#include <bits/stdc++.h>
using namespace std;

vector<int> g[200005];
int in[200005], out[200005], t = 0;
int tree[200005 * 4];

void dfs(int v, int p) {
    in[v] = ++t;
    for (int u : g[v]) {
        if (u != p)
            dfs(u, v);
    }
    out[v] = t;
}

void update(int pos, int val, int tl, int tr, int v) {
    if (tl == tr) {
        tree[v] += val;
    } else {
        int tm = (tl + tr) / 2;
        if (pos <= tm)
            update(pos, val, tl, tm, v*2);
        else
            update(pos, val, tm+1, tr, v*2+1);
        tree[v] = tree[v*2] + tree[v*2+1];
    }
}

int query(int l, int r, int tl, int tr, int v) {
    if (l > r) return 0;
    if (l == tl && r == tr)
        return tree[v];
    int tm = (tl + tr) / 2;
    return query(l, min(r, tm), tl, tm, v*2) +
           query(max(l, tm+1), r, tm+1, tr, v*2+1);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, q;
    cin >> n >> q;
    for(int i=0;i<n-1;i++){
        int a,b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    dfs(1, 0);
    while(q--){
        int p, x;
        cin >> p >> x;
        update(in[p], x, 1, n, 1);
    }
    for(int i=1;i<=n;i++){
        cout << query(in[i], out[i], 1, n, 1) << " ";
    }
}
